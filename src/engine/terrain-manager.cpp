#include "terrain-manager.h"
#include <hedgelib/models/hl_hh_model.h>
#include <hedgelib/hh/hl_hh_needle.h>
#include "graphics/model.h"
#include "graphics/helpers.h"
#include "../io/needle-archive.h"
#include "../io/mirage-model.h"
#include "../app.h"
#include "../io/file.h"
#include "../io/memory-file.h"
#include "../io/pointcloud.h"
#include "../io/density-pointcloud.h"
#include "../io/density-setting.h"

void TerrainInstance::setPosition(const glm::vec3& position) {
    glm::mat4x4 worldMat{ model->getWorldMatrix(name) };
    worldMat[3].x = position.x;
    worldMat[3].y = position.y;
    worldMat[3].z = position.z;
    model->setWorldMatrix(name, worldMat);
}

glm::vec3 TerrainInstance::getPosition() {
    glm::mat4x4 worldMat{ model->getWorldMatrix(name) };
    return { worldMat[3].x, worldMat[3].y, worldMat[3].z };
}

void TerrainSet::setVisible(bool visibility) {
    if (visible == visibility) return;

    visible = visibility;
    for (auto& instance : instances)
        instance.model->visible = visibility;
}

void TerrainManager::init() {

}

void TerrainManager::loadPointcloudModel(IFile* file) {
	auto& includeManager = Application::instance->includeManager;
	includeManager.registerDirectory(file->getParent()->getFullPath());

    auto fileData = file->getFileData();
    const auto rawPointCloud = hl::bina::fix64<pointcloud::PointCloud>(fileData.data(), fileData.size());
    
    std::unordered_map<const char*, std::vector<pointcloud::Point>> pointsByName{};

    for (auto x = 0; x < rawPointCloud->count; x++) {
        auto& point = rawPointCloud->points[x];
        pointsByName[point.resourceName.get()].emplace_back(point);
    }

    auto& terrainSet = terrainSets.emplace_back();
    terrainSet.name = file->getName();
    for (const auto& [name, set] : pointsByName) {
        std::unique_ptr<IFile> file{ includeManager.getFile(std::string{ name } + ".terrain-model") };

        if (!file)
            file = includeManager.getFile(std::string{ name } + ".model");

        if (file) {
            std::vector<char> modelData{};

            char signature[8];
            file->read(signature, sizeof(signature), 1, false);
            if (memcmp(signature, "NEDARCV1", 8) == 0)
                modelData = loadNeedleArchive(file.get());
            else
                modelData = file->getFileData();
            
            std::vector<hl::hh::mirage::mesh_group> meshGroups{};

            MemoryFile memFile{ modelData };
            if (isTerrainModel(&memFile)) {
                LOAD_HEDGELIB_FORMAT(hl::hh::mirage::terrain_model, terrainModel, modelData.data());
                meshGroups = std::move(terrainModel.meshGroups);
            }
            else {
                LOAD_HEDGELIB_FORMAT(hl::hh::mirage::skeletal_model, skeletalModel, modelData.data());
                meshGroups = std::move(skeletalModel.meshGroups);
            }

            ModelDescription modelDesc{};
            bool modelExists{ false };
            auto& instances = modelDesc.instances;
            Model* model{ nullptr };
            if (auto* existingModel = Graphics::instance->getModel(name)) {
                modelExists = true;
                model = existingModel;
            }
            else {
                model = new Model{};
            }

            unsigned int instanceIndex{ 0 };
            for (auto& instance : set) {
                auto& newInstance = instances[instance.instanceName.get()];
                newInstance.worldMatrix = 
                    glm::translate({ 1 }, CONV_HL_MATH(glm::vec3, instance.position)) *
                    glm::toMat4(glm::quat{ CONV_HL_MATH(glm::vec3, instance.rotation) }) *
                    glm::scale({ 1 }, CONV_HL_MATH(glm::vec3, instance.scale));
				glm::mat4x4 flipX{ 1 };
				flipX[0][0] = -1;
				newInstance.worldMatrix = flipX * newInstance.worldMatrix * flipX;

                auto& terrainInstance = terrainSet.instances.emplace_back();
                terrainInstance.name = instance.instanceName.get();
                terrainInstance.model = model;
                instanceIndex++;
            }

            if (modelExists) {
                model->addInstances(instances);
            }
            else {
                modelDesc.meshResources = loadMirageModel(meshGroups, modelDesc.instances.size() > 1);

			    model->init(modelDesc, Graphics::instance->renderContext);

			    Graphics::instance->models[name] = model;
            }
        }
    }
}

void TerrainManager::loadDensity(IDirectory* path) {
    auto& includeManager = Application::instance->includeManager;
	includeManager.registerDirectory(path->getFullPath());

    auto densitySetting = path->getFileByExtension(".densitysetting");
    auto densityPointcloud = path->getFileByExtension(".densitypointcloud");

    if (!densitySetting || !densityPointcloud) return;

    auto settingFileData = densitySetting->getFileData();
    const auto rawDensitySetting = hl::bina::fix64<densitysetting::DensitySetting>(settingFileData.data(), settingFileData.size());

    auto pointcloudFileData = densityPointcloud->getFileData();
    const auto rawDensityPointcloud = hl::bina::fix64<densitypointcloud::DensityPointCloud>(pointcloudFileData.data(), pointcloudFileData.size());

    std::unordered_map<unsigned int, std::vector<densitypointcloud::Instance>> sortedInstances{};
    for (auto x = 0; x < rawDensityPointcloud->instanceCount; x++) {
        auto& instance = rawDensityPointcloud->instances[x];
        sortedInstances[instance.densitySettingReferenceId].emplace_back(instance);
    }

    for (const auto& [id, set] : sortedInstances) {
        std::string modelName{ rawDensitySetting->models[rawDensitySetting->lodGroupReferences[rawDensitySetting->lodGroups[id].lodGroupReferenceOffset].index].name.get() };

        std::unique_ptr<IFile> file{ includeManager.getFile(modelName + ".terrain-model") };

        if (!file)
            file = includeManager.getFile(modelName + ".model");

        if (file) {
            std::vector<char> modelData{};

            char signature[8];
            file->read(signature, sizeof(signature), 1, false);
            if (memcmp(signature, "NEDARCV1", 8) == 0)
                modelData = loadNeedleArchive(file.get());
            else
                modelData = file->getFileData();
            
            std::vector<hl::hh::mirage::mesh_group> meshGroups{};

            MemoryFile memFile{ modelData };
            if (isTerrainModel(&memFile)) {
                LOAD_HEDGELIB_FORMAT(hl::hh::mirage::terrain_model, terrainModel, modelData.data());
                meshGroups = std::move(terrainModel.meshGroups);
            }
            else {
                LOAD_HEDGELIB_FORMAT(hl::hh::mirage::skeletal_model, skeletalModel, modelData.data());
                meshGroups = std::move(skeletalModel.meshGroups);
            }

            ModelDescription modelDesc{};
            bool modelExists{ false };
            auto& instances = modelDesc.instances;
            Model* model{ nullptr };
            if (auto* existingModel = Graphics::instance->getModel(modelName)) {
                modelExists = true;
                model = existingModel;
            }
            else {
                model = new Model{};
            }

            unsigned int instanceIndex{ 0 };
            for (auto& instance : set) {
                auto& newInstance = instances[std::to_string(instanceIndex)];
                newInstance.worldMatrix = 
                    glm::translate({ 1 }, CONV_HL_MATH(glm::vec3, instance.position)) *
                    glm::toMat4(glm::quat{ CONV_HL_MATH(glm::vec3, instance.rotation) }) *
                    glm::scale({ 1 }, CONV_HL_MATH(glm::vec3, instance.scale));
				glm::mat4x4 flipX{ 1 };
				flipX[0][0] = -1;
				newInstance.worldMatrix = flipX * newInstance.worldMatrix * flipX;

                /*auto& terrainInstance = terrainSet.instances.emplace_back();
                terrainInstance.name = instance.instanceName.get();
                terrainInstance.model = model;*/
                instanceIndex++;
            }

            if (modelExists) {
                model->addInstances(instances);
            }
            else {
                modelDesc.meshResources = loadMirageModel(meshGroups, modelDesc.instances.size() > 1);

			    model->init(modelDesc, Graphics::instance->renderContext);

			    Graphics::instance->models[modelName] = model;
            }
        }
    }
}

void TerrainManager::loadSector(IDirectory* path) {
    auto pcmodels = path->getFilesByExtension(".pcmodel");
    for (auto& file : pcmodels)
        loadPointcloudModel(file.get());
}
