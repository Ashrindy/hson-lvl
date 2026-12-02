#include "terrain-manager.h"
#include <hedgelib/io/hl_bina.h>
#include <hedgelib/io/hl_file.h>
#include <hedgelib/hl_memory.h>
#include <hedgelib/hl_math.h>
#include <hedgelib/models/hl_hh_model.h>
#include <hedgelib/hh/hl_hh_needle.h>
#include "graphics/model.h"
#include "graphics/helpers.h"
#include "../io/needle-archive.h"
#include "../io/mirage-model.h"
#include "../app.h"
#include "../io/file.h"
#include "../io/memory-file.h"

void TerrainSet::setVisible(bool visibility) {
    if (visible == visibility) return;

    visible = visibility;
    for (auto& instance : instances)
        instance.model->visible = visibility;
}

void TerrainManager::init() {

}

struct Point {
    hl::off64<const char> instanceName;
    hl::off64<const char> resourceName;
    hl::vec3 position;
    hl::vec3 rotation;
    int rotationOrder;
    hl::vec3 scale;
    long long unk;

    template<bool swapOffsets = true>
	inline void endian_swap() noexcept
	{
		hl::endian_swap<swapOffsets>(instanceName);
		hl::endian_swap<swapOffsets>(resourceName);
		hl::endian_swap(position);
		hl::endian_swap(rotation);
		hl::endian_swap(rotationOrder);
		hl::endian_swap(scale);
		hl::endian_swap(unk);
	}

    inline void fix(hl::bina::endian_flag endianFlag) {
        
    }
};
HL_STATIC_ASSERT_SIZE(Point, 0x40);

struct PointCloud {
    int magic;
    int version;
    hl::off64<Point> points;
    int count;

    template<bool swapOffsets = true>
	inline void endian_swap() noexcept
	{
		hl::endian_swap(magic);
		hl::endian_swap(version);
		hl::endian_swap<swapOffsets>(points);
	}

    inline void fix(hl::bina::endian_flag endianFlag) {

    }
};
HL_STATIC_ASSERT_SIZE(PointCloud, 0x18);

void TerrainManager::load(const std::filesystem::path& path) {
	auto& includeManager = Application::instance->includeManager;
	includeManager.registerDirectory(path.parent_path());

    File file{ path, "rb" };
    auto fileData = file.getFileData();
    const auto rawPointCloud = hl::bina::fix64<PointCloud>(fileData.data(), fileData.size());
    
    std::unordered_map<const char*, std::vector<Point>> pointsByName{};

    for (auto x = 0; x < rawPointCloud->count; x++) {
        auto& point = rawPointCloud->points[x];
        pointsByName[point.resourceName.get()].emplace_back(point);
    }

    auto& terrainSet = terrainSets.emplace_back();
    terrainSet.name = path.stem().string();
    for (auto& set : pointsByName) {
        std::filesystem::path modelPath{ includeManager.getFilepath(std::string{ set.first } + ".terrain-model") };

        if (!std::filesystem::exists(modelPath))
            modelPath = includeManager.getFilepath(std::string{ set.first } + ".model");

        if (std::filesystem::exists(modelPath)) {
            std::vector<char> modelData{};

            {
                File file{ modelPath, "rb" };
                char signature[8];
                file.read(signature, sizeof(signature), 1, false);
                if (memcmp(signature, "NEDARCV1", 8) == 0)
                    modelData = loadNeedleArchive(&file);
                else
                    modelData = file.getFileData();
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

void TerrainManager::loadFolder(const std::filesystem::path& path) {
    for (auto file : std::filesystem::directory_iterator{ path })
        if (file.path().extension() == ".pcmodel")
            load(file.path());
}
