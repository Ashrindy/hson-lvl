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

// Test code, TODO is to register all the instances to have control over them.
void TerrainManager::load(const std::filesystem::path& path) {
	auto& includeManager = Application::instance->includeManager;
	includeManager.registerDirectory(path.parent_path());

    hl::blob blob{ path.wstring().c_str() };
    const auto rawPointCloud = hl::bina::fix64<PointCloud>(blob);
    
    std::unordered_map<const char*, std::vector<Point>> pointsByName{};

    for (auto x = 0; x < rawPointCloud->count; x++) {
        auto& point = rawPointCloud->points[x];
        pointsByName[point.resourceName.get()].emplace_back(point);
    }

    for (auto& set : pointsByName) {
        std::filesystem::path modelPath{ includeManager.getFilepath(std::string{ set.first } + ".terrain-model") };

        if (std::filesystem::exists(modelPath)) {
            hl::hh::mirage::terrain_model terrainModel{};

			FILE* file = fopen(modelPath.string().c_str(), "rb");
			char signature[8];
			fread(signature, sizeof(signature), 1, file);
			fclose(file);
			if (memcmp(signature, "NEDARCV1", 8) == 0) 
				terrainModel = loadTerrainNeedleArchive(modelPath.wstring().c_str());
			else
				terrainModel = { modelPath.wstring() };

            std::vector<ModelInstance> instances{};

            for (auto& instance : set.second) {
                auto& newInstance = instances.emplace_back();
                newInstance.worldMatrix = 
                    glm::translate(glm::mat4(1), *(glm::vec3*)&instance.position) *
                    glm::toMat4(glm::quat(*(glm::vec3*)&instance.rotation)) *
                    glm::scale(glm::mat4(1), *(glm::vec3*)&instance.scale);
				glm::mat4x4 flipX{ 1 };
				flipX[0][0] = -1;
				newInstance.worldMatrix = flipX * newInstance.worldMatrix * flipX;
            }

			ShaderResource* shader = Graphics::instance->getShaderResource("basic");
			if (instances.size() > 1)
				shader = Graphics::instance->getShaderResource("instance");

            Model* model = new Model{};
			
			model->init({
                .meshResources = loadMirageTerrainModel(terrainModel, instances.size() > 1),
                .instances = instances
            }, Graphics::instance->renderContext);

			Graphics::instance->models.push_back(model);
        }
    }
}
