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
    terrainSet.loadTime.start();
    terrainSet.name = file->getName();
    for (const auto& [name, set] : pointsByName) {
        createMirageModel({ name }, [&set, &terrainSet](std::unordered_map<std::string, ModelInstance>& instances, Model* model) {
            unsigned int instanceIndex{ 0 };
            for (auto& instance : set) {
                auto& newInstance = instances[instance.instanceName.get()];
                newInstance.worldMatrix = 
                    glm::translate({ 1 }, CONV_HL_MATH(glm::vec3, instance.position)) *
                    glm::toMat4(glm::quat{ CONV_HL_MATH(glm::vec3, instance.rotation) }) *
                    glm::scale({ 1 }, CONV_HL_MATH(glm::vec3, instance.scale));
                glm::mat4x4 flipZ{ 1 };
                flipZ[2][2] = -1;
                newInstance.worldMatrix = flipZ * newInstance.worldMatrix * flipZ;
                auto& terrainInstance = terrainSet.instances.emplace_back();
                terrainInstance.name = instance.instanceName.get();
                terrainInstance.model = model;
                instanceIndex++;
            }
        });
    }
    terrainSet.loadTime.end();
}

void TerrainManager::loadDensity(IDirectory* path) {
    densityLoadTime.start();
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
        auto& lodGroup = rawDensitySetting->lodGroups[id];
        std::vector<std::string> modelNames{};
        for (auto x = 0; x < lodGroup.lodGroupReferenceCount; x++) {
            modelNames.emplace_back(rawDensitySetting->models[rawDensitySetting->lodGroupReferences[x].index].name.get());
        }

        createMirageModel(modelNames, [&set](std::unordered_map<std::string, ModelInstance>& instances, Model* model) {
            unsigned int instanceIndex{ 0 };
            for (auto& instance : set) {
                auto& newInstance = instances[std::to_string(instanceIndex)];
                newInstance.worldMatrix = 
                    glm::translate({ 1 }, CONV_HL_MATH(glm::vec3, instance.position)) *
                    glm::toMat4(CONV_HL_MATH(glm::quat, instance.rotation)) *
                    glm::scale({ 1 }, CONV_HL_MATH(glm::vec3, instance.scale));
                glm::mat4x4 flipZ{ 1 };
                flipZ[2][2] = -1;
                newInstance.worldMatrix = flipZ * newInstance.worldMatrix * flipZ;

                /*auto& terrainInstance = terrainSet.instances.emplace_back();
                terrainInstance.name = instance.instanceName.get();
                terrainInstance.model = model;*/
                instanceIndex++;
            }
        });
    }
    densityLoadTime.end();
}

void TerrainManager::loadHE2DynamicSector(IDirectory* path) {
    auto pcmodels = path->getFilesByExtension(".pcmodel");
    for (auto& file : pcmodels)
        loadPointcloudModel(file.get());
}

void TerrainManager::loadHE2SimpleSector(IDirectory* path) {
	auto& includeManager = Application::instance->includeManager;
	includeManager.registerDirectory(path->getFullPath());

    auto& terrainSet = terrainSets.emplace_back();
    terrainSet.name = path->getStem();
    terrainSet.loadTime.start();
    auto terrainModels = path->getFilesByExtension(".terrain-model");
    auto models = path->getFilesByExtension(".model");
    for (auto& terrainModel : terrainModels) {
        auto name = terrainModel->getName();
        createMirageModel({ name }, [name, &terrainSet](std::unordered_map<std::string, ModelInstance>& instances, Model* model) {
            auto& newInstance = instances["main"];
            newInstance.worldMatrix = { 1 };
            glm::mat4x4 flipZ{ 1 };
            flipZ[2][2] = -1;
            newInstance.worldMatrix = flipZ * newInstance.worldMatrix * flipZ;
            auto& terrainInstance = terrainSet.instances.emplace_back();
            terrainInstance.name = name;
            terrainInstance.model = model;
        });
    }

    for (auto& model : models) {
        auto name = model->getName();
        createMirageModel({ name }, [name, &terrainSet](std::unordered_map<std::string, ModelInstance>& instances, Model* model) {
            auto& newInstance = instances["main"];
            newInstance.worldMatrix = { 1 };
            glm::mat4x4 flipZ{ 1 };
            flipZ[2][2] = -1;
            newInstance.worldMatrix = flipZ * newInstance.worldMatrix * flipZ;
            auto& terrainInstance = terrainSet.instances.emplace_back();
            terrainInstance.name = name;
            terrainInstance.model = model;
        });
    }
    terrainSet.loadTime.end();
}

void TerrainManager::loadTerrain(IDirectory* path) {
    loadTime.start();
    auto terrainType = Application::instance->templateManager.getTerrainType();
        auto& includeManager = Application::instance->includeManager;

    if (terrainType == "he2-simple") {
        for (auto& dir : path->getDirectories())
            loadHE2SimpleSector(dir.get());
    }
    else if (terrainType == "he2-dynamic") {
        auto stageId = path->getName();
        auto fullpath = path->getFullPath();
	    includeManager.registerDirectory(fullpath / (stageId + std::string{ "_obj.pac" }));
        loadHE2DynamicSector(fullpath / (stageId + std::string{ "_trr_s00.pac" }));
        loadDensity(fullpath / (stageId + std::string{ "_trr_density.pac" }));
    }
    loadTime.end();
}
