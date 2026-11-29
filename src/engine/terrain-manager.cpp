#include "terrain-manager.h"
#include <hedgelib/io/hl_bina.h>
#include <hedgelib/io/hl_file.h>
#include <hedgelib/hl_memory.h>
#include <hedgelib/hl_math.h>
#include <hedgelib/models/hl_hh_model.h>
#include <hedgelib/hh/hl_hh_needle.h>
#include "graphics/model.h"
#include "graphics/helpers.h"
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

constexpr static plume::RenderFormat toPlume(const hl::hh::mirage::raw_vertex_format format) {
	switch (format) {
	case hl::hh::mirage::raw_vertex_format::float1: return plume::RenderFormat::R32_FLOAT;
	case hl::hh::mirage::raw_vertex_format::float2: return plume::RenderFormat::R32G32_FLOAT;
	case hl::hh::mirage::raw_vertex_format::float3: return plume::RenderFormat::R32G32B32_FLOAT;
	case hl::hh::mirage::raw_vertex_format::float4: return plume::RenderFormat::R32G32B32A32_FLOAT;

	case hl::hh::mirage::raw_vertex_format::int1: 
	case hl::hh::mirage::raw_vertex_format::int1_norm: return plume::RenderFormat::R32_SINT;
	case hl::hh::mirage::raw_vertex_format::int2: 
	case hl::hh::mirage::raw_vertex_format::int2_norm: return plume::RenderFormat::R32G32_SINT;
	case hl::hh::mirage::raw_vertex_format::int4: 
	case hl::hh::mirage::raw_vertex_format::int4_norm: return plume::RenderFormat::R32G32B32A32_SINT;

	case hl::hh::mirage::raw_vertex_format::uint1: 
	case hl::hh::mirage::raw_vertex_format::uint1_norm: return plume::RenderFormat::R32_UINT;
	case hl::hh::mirage::raw_vertex_format::uint2: 
	case hl::hh::mirage::raw_vertex_format::uint2_norm: return plume::RenderFormat::R32G32_UINT;
	case hl::hh::mirage::raw_vertex_format::uint4: 
	case hl::hh::mirage::raw_vertex_format::uint4_norm: return plume::RenderFormat::R32G32B32A32_UINT;

	case hl::hh::mirage::raw_vertex_format::byte4:
	case hl::hh::mirage::raw_vertex_format::byte4_norm: return plume::RenderFormat::R8G8B8A8_SINT;

	case hl::hh::mirage::raw_vertex_format::d3d_color:
	case hl::hh::mirage::raw_vertex_format::ubyte4:
	case hl::hh::mirage::raw_vertex_format::ubyte4_norm: return plume::RenderFormat::R8G8B8A8_UINT;

	case hl::hh::mirage::raw_vertex_format::short2: return plume::RenderFormat::R16G16_SINT;
	case hl::hh::mirage::raw_vertex_format::short2_norm: return plume::RenderFormat::R16G16_SNORM;
	case hl::hh::mirage::raw_vertex_format::short4: return plume::RenderFormat::R16G16B16A16_SINT;
	case hl::hh::mirage::raw_vertex_format::short4_norm: return plume::RenderFormat::R16G16B16A16_SNORM;

	case hl::hh::mirage::raw_vertex_format::ushort2: return plume::RenderFormat::R16G16_UINT;
	case hl::hh::mirage::raw_vertex_format::ushort2_norm: return plume::RenderFormat::R16G16_UNORM;
	case hl::hh::mirage::raw_vertex_format::ushort4: return plume::RenderFormat::R16G16B16A16_UINT;
	case hl::hh::mirage::raw_vertex_format::ushort4_norm: return plume::RenderFormat::R16G16B16A16_UNORM;

	case hl::hh::mirage::raw_vertex_format::udec3:
	case hl::hh::mirage::raw_vertex_format::udec3_norm: return plume::RenderFormat::R32_UINT;

	case hl::hh::mirage::raw_vertex_format::dec3:
	case hl::hh::mirage::raw_vertex_format::dec3_norm: return plume::RenderFormat::R32_SINT;

	case hl::hh::mirage::raw_vertex_format::uhend3:
	case hl::hh::mirage::raw_vertex_format::uhend3_norm:
	case hl::hh::mirage::raw_vertex_format::udhen3:
	case hl::hh::mirage::raw_vertex_format::udhen3_norm: return plume::RenderFormat::R32_UINT;

	case hl::hh::mirage::raw_vertex_format::hend3:
	case hl::hh::mirage::raw_vertex_format::hend3_norm:
	case hl::hh::mirage::raw_vertex_format::dhen3:
	case hl::hh::mirage::raw_vertex_format::dhen3_norm: return plume::RenderFormat::R32_SINT;

	case hl::hh::mirage::raw_vertex_format::float16_2: return plume::RenderFormat::R16G16_FLOAT;
	case hl::hh::mirage::raw_vertex_format::float16_4: return plume::RenderFormat::R16G16B16A16_FLOAT;

	default: return plume::RenderFormat::UNKNOWN;
	}
}

constexpr static const char* toPlume(const hl::hh::mirage::raw_vertex_type type) {
	switch (type) {
	case hl::hh::mirage::raw_vertex_type::position:     return "POSITION";
	case hl::hh::mirage::raw_vertex_type::blend_weight: return "BLENDWEIGHT";
	case hl::hh::mirage::raw_vertex_type::blend_indices:return "BLENDINDICES";
	case hl::hh::mirage::raw_vertex_type::normal:       return "NORMAL";
	case hl::hh::mirage::raw_vertex_type::psize:        return "PSIZE";
	case hl::hh::mirage::raw_vertex_type::texcoord:     return "TEXCOORD";
	case hl::hh::mirage::raw_vertex_type::tangent:      return "TANGENT";
	case hl::hh::mirage::raw_vertex_type::binormal:     return "BINORMAL";
	case hl::hh::mirage::raw_vertex_type::tess_factor:  return "TESSFACTOR";
	case hl::hh::mirage::raw_vertex_type::position_t:   return "POSITIONT";
	case hl::hh::mirage::raw_vertex_type::color:        return "COLOR";
	case hl::hh::mirage::raw_vertex_type::fog:          return "FOG";
	case hl::hh::mirage::raw_vertex_type::depth:        return "DEPTH";
	case hl::hh::mirage::raw_vertex_type::sample:       return "SAMPLE";
	default: return "";
	}
}

// Test code, TODO is to register all the instances to have control over them.
void TerrainManager::load(const std::filesystem::path& path) {
    hl::blob blob{ path.wstring().c_str() };
    const auto rawPointCloud = hl::bina::fix64<PointCloud>(blob);
    
    std::unordered_map<const char*, std::vector<Point>> pointsByName{};

    for (auto x = 0; x < rawPointCloud->count; x++) {
        auto& point = rawPointCloud->points[x];
        pointsByName[point.resourceName.get()].emplace_back(point);
    }

    for (auto& set : pointsByName) {
        std::filesystem::path modelPath{ path.parent_path() / std::filesystem::path{ set.first } };
        modelPath += ".terrain-model";

        if (std::filesystem::exists(modelPath)) {
            hl::hh::mirage::terrain_model terrainModel{};

			FILE* file = fopen(modelPath.string().c_str(), "rb");
			char signature[8];
			fread(signature, sizeof(signature), 1, file);
			fclose(file);
			if (memcmp(signature, "NEDARCV1", 8) == 0) {
				// TODO: Implement support
				continue;
			}
			else {
				terrainModel = { modelPath.wstring().c_str() };
			}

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
			std::vector<MeshResource*> meshResources{};
            for (auto& mesh : terrainModel.meshGroups[0].opaq) {
                MeshResource* meshResource = new MeshResource{};

                std::vector<plume::RenderInputElement> vertexLayout;
				unsigned int elementIndex{ 0 };
				unsigned int positionOffset{ 0 };
                for (auto& elem : mesh.vertexElements) {
                    vertexLayout.emplace_back(toPlume(elem.type), elem.index, elementIndex, toPlume(elem.format), 0, elem.offset);
					if (elem.type == hl::hh::mirage::raw_vertex_type::position)
						positionOffset = elem.offset;
					elementIndex++;
				}
				int stride{ getStride(vertexLayout) };

                size_t verticesSize = stride * mesh.vertexCount;
                unsigned char* vertices = new unsigned char[verticesSize];
                memcpy(vertices, mesh.vertices.get(), verticesSize);
				for (auto x = 0; x < mesh.vertexCount; x++) {
					float* posX = (float*)&vertices[(x * stride) + positionOffset];
					(*posX) *= -1;
				}

                size_t indicesSize = mesh.faces.size() * sizeof(unsigned short);
                unsigned short* indices = new unsigned short[indicesSize];
                memcpy(indices, mesh.faces.data(), indicesSize);

                meshResource->init({
                    .vertices = vertices,
                    .vertexCount = mesh.vertexCount,
                    .vertexLayout = vertexLayout,
                    .vertexStride = stride,
                    .indices = indices,
                    .indexCount = mesh.faces.size(),
                    .shaderResource = shader
                }, Graphics::instance->renderContext);

				Graphics::instance->meshResources.push_back(meshResource);
				meshResources.push_back(meshResource);
            }

			model->init({
                .meshResources = meshResources,
                .instances = instances
            }, Graphics::instance->renderContext);

			Graphics::instance->models.push_back(model);
        }
    }
}
