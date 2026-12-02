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

void TerrainSet::setVisible(bool visibility) {
    if (visible == visibility) return;

    visible = visibility;
    for (auto& instance : instances)
        instance.model->visible = visibility;
}

void TerrainManager::init() {

}

void TerrainManager::load(IFile* file) {
	auto& includeManager = Application::instance->includeManager;
	includeManager.registerDirectory(file->getParent()->getFullPath());

    auto fileData = file->getFileData();
    const auto rawPointCloud = hl::bina::fix64<PointCloud>(fileData.data(), fileData.size());
    
    std::unordered_map<const char*, std::vector<Point>> pointsByName{};

    for (auto x = 0; x < rawPointCloud->count; x++) {
        auto& point = rawPointCloud->points[x];
        pointsByName[point.resourceName.get()].emplace_back(point);
    }

    auto& terrainSet = terrainSets.emplace_back();
    terrainSet.name = file->getName();
    for (auto& set : pointsByName) {
        std::filesystem::path modelPath{ includeManager.getFilepath(std::string{ set.first } + ".terrain-model") };

        if (!std::filesystem::exists(modelPath))
            modelPath = includeManager.getFilepath(std::string{ set.first } + ".model");

        if (std::filesystem::exists(modelPath)) {
            std::vector<char> modelData{};

            {
                auto file{ IFile::getFile(modelPath) };
                char signature[8];
                file->read(signature, sizeof(signature), 1, false);
                if (memcmp(signature, "NEDARCV1", 8) == 0)
                    modelData = loadNeedleArchive(file.get());
                else
                    modelData = file->getFileData();
            }
            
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

            std::vector<ModelInstance> instances{};

            Model* model = new Model{};

            unsigned int instanceIndex{ 0 };
            for (auto& instance : set.second) {
                auto& newInstance = instances.emplace_back();
                newInstance.worldMatrix = 
                    glm::translate(glm::mat4(1), *(glm::vec3*)&instance.position) *
                    glm::toMat4(glm::quat(*(glm::vec3*)&instance.rotation)) *
                    glm::scale(glm::mat4(1), *(glm::vec3*)&instance.scale);
				glm::mat4x4 flipX{ 1 };
				flipX[0][0] = -1;
				newInstance.worldMatrix = flipX * newInstance.worldMatrix * flipX;

                auto& terrainInstance = terrainSet.instances.emplace_back();
                terrainInstance.name = instance.instanceName.get();
                terrainInstance.model = model;
                terrainInstance.instanceIndex = instanceIndex;
                instanceIndex++;
            }

			model->init({
                .meshResources = loadMirageModel(meshGroups, instances.size() > 1),
                .instances = instances
            }, Graphics::instance->renderContext);

			Graphics::instance->models.push_back(model);
        }
    }
}

void TerrainManager::loadDir(IDirectory* path) {
    auto pcmodels = path->getFilesByExtension(".pcmodel");
    for (auto& file : pcmodels)
        load(file.get());
}
