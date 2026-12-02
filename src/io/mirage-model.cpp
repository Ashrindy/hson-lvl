#include "mirage-model.h"
#include "texture.h"
#include "../app.h"
#include "../engine/graphics/graphics.h"
#include "../engine/graphics/helpers.h"
#include <hedgelib/materials/hl_hh_material.h>
#include "hedgelib-helpers.h"
#include "file.h"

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

inline std::vector<TextureResource*> loadMirageMaterial(IFile* file) {
    std::vector<TextureResource*> textureResources;

    std::vector<char> fileData = file->getFileData();
    LOAD_HEDGELIB_FORMAT(hl::hh::mirage::material, material, fileData.data());

    std::filesystem::path diffusePath{};
    auto& includeManager = Application::instance->includeManager;
    for (auto& tex : material.texset) {
        if (tex.type == "diffuse") {
            diffusePath = includeManager.getFilepath(tex.texName + ".dds");
            break;
        }
    }

    if (std::filesystem::exists(diffusePath)) {
        // TODO: Make a general function that will decide this on its own, based on the needed type (whether it's a real file or not).
        File textureFile{ diffusePath, "rb" };
        textureResources.push_back(loadTexture(&textureFile));
    }
    
    return textureResources;
}

void loadMeshSlot(const hl::hh::mirage::mesh& mesh, ShaderResource* shader, ShaderResource* textureShader, std::vector<MeshResource*>& meshResources) {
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

    std::vector<TextureResource*> textureResources{};
    std::filesystem::path materialPath{ Application::instance->includeManager.getFilepath(mesh.material.name() + ".material") };
    if (std::filesystem::exists(materialPath)) {
        // TODO: Make a general function that will decide this on its own, based on the needed type (whether it's a real file or not).
        File materialFile{ materialPath, "rb" };
        textureResources = loadMirageMaterial(&materialFile);
    }

	meshResources.push_back(Graphics::instance->registerMeshResource(
		{
			.vertices = vertices,
			.vertexCount = mesh.vertexCount,
			.vertexLayout = vertexLayout,
			.vertexStride = stride,
			.indices = indices,
			.indexCount = mesh.faces.size(),
			.shaderResource = textureResources.size() == 0 ? shader : textureShader,
            .textures = textureResources,
			.enableAlphaBlending = true
		}
	));
}

std::vector<MeshResource*> loadMirageModel(const std::vector<hl::hh::mirage::mesh_group>& meshGroups, bool instanced) {
    ShaderResource* shader = Graphics::instance->getShaderResource("basic");
    ShaderResource* textureShader = Graphics::instance->getShaderResource("texture_basic");
	if (instanced) {
        shader = Graphics::instance->getShaderResource("instance");
		textureShader = Graphics::instance->getShaderResource("texture_instance");
    }

    std::vector<MeshResource*> meshResources{};
    for (auto& mesh : meshGroups[0].opaq) loadMeshSlot(mesh, shader, textureShader, meshResources);
    for (auto& mesh : meshGroups[0].punch) loadMeshSlot(mesh, shader, textureShader, meshResources);
    for (auto& mesh : meshGroups[0].trans) loadMeshSlot(mesh, shader, textureShader, meshResources);

    return meshResources;
}

bool isTerrainModel(IFile* file) {
	file->seek(8, IFile::SeekType::START);
	int offsetsOffset;
	file->read(&offsetsOffset, sizeof(int), 1);
	int offsetsCount;
	file->read(&offsetsCount, sizeof(int), 1);

	hl::endian_swap(offsetsOffset);
	hl::endian_swap(offsetsCount);
	if (offsetsCount == 0 || offsetsOffset == 0)
		return false;
	
	file->seek(offsetsOffset, IFile::SeekType::START);
	
	unsigned int maxOffsetCount = std::min(offsetsCount, 5);
	int* offsets = new int[maxOffsetCount];
	file->read(offsets, sizeof(int), maxOffsetCount);

	int mainOffset = offsets[0];
	hl::endian_swap(mainOffset);
	for (unsigned int i = 1; i < maxOffsetCount; i++) {
		int offsetValue = offsets[i];
		hl::endian_swap(offsetValue);
		if ((offsetValue - mainOffset) == 0x10)
			return false;
	}
	
	delete[] offsets;
	return true;
}
