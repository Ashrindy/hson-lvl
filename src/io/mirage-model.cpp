#include "mirage-model.h"
#include "../app.h"
#include "../engine/graphics/graphics.h"
#include "../engine/graphics/helpers.h"
#include <hedgelib/materials/hl_hh_material.h>
#include <dds.hpp>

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

constexpr static plume::RenderFormat toPlume(const DXGI_FORMAT format) {
    switch (format) {
    case DXGI_FORMAT_R32G32B32A32_TYPELESS: return plume::RenderFormat::R32G32B32A32_TYPELESS;
    case DXGI_FORMAT_R32G32B32A32_FLOAT:    return plume::RenderFormat::R32G32B32A32_FLOAT;
    case DXGI_FORMAT_R32G32B32A32_UINT:     return plume::RenderFormat::R32G32B32A32_UINT;
    case DXGI_FORMAT_R32G32B32A32_SINT:     return plume::RenderFormat::R32G32B32A32_SINT;
    case DXGI_FORMAT_R32G32B32_TYPELESS: return plume::RenderFormat::R32G32B32_TYPELESS;
    case DXGI_FORMAT_R32G32B32_FLOAT:    return plume::RenderFormat::R32G32B32_FLOAT;
    case DXGI_FORMAT_R32G32B32_UINT:     return plume::RenderFormat::R32G32B32_UINT;
    case DXGI_FORMAT_R32G32B32_SINT:     return plume::RenderFormat::R32G32B32_SINT;
    case DXGI_FORMAT_R16G16B16A16_TYPELESS: return plume::RenderFormat::R16G16B16A16_TYPELESS;
    case DXGI_FORMAT_R16G16B16A16_FLOAT:    return plume::RenderFormat::R16G16B16A16_FLOAT;
    case DXGI_FORMAT_R16G16B16A16_UNORM:    return plume::RenderFormat::R16G16B16A16_UNORM;
    case DXGI_FORMAT_R16G16B16A16_UINT:     return plume::RenderFormat::R16G16B16A16_UINT;
    case DXGI_FORMAT_R16G16B16A16_SNORM:    return plume::RenderFormat::R16G16B16A16_SNORM;
    case DXGI_FORMAT_R16G16B16A16_SINT:     return plume::RenderFormat::R16G16B16A16_SINT;
    case DXGI_FORMAT_R32G32_TYPELESS: return plume::RenderFormat::R32G32_TYPELESS;
    case DXGI_FORMAT_R32G32_FLOAT:    return plume::RenderFormat::R32G32_FLOAT;
    case DXGI_FORMAT_R32G32_UINT:     return plume::RenderFormat::R32G32_UINT;
    case DXGI_FORMAT_R32G32_SINT:     return plume::RenderFormat::R32G32_SINT;
    case DXGI_FORMAT_D32_FLOAT_S8X24_UINT: return plume::RenderFormat::D32_FLOAT_S8_UINT;
    case DXGI_FORMAT_D32_FLOAT:            return plume::RenderFormat::D32_FLOAT;
    case DXGI_FORMAT_D16_UNORM:            return plume::RenderFormat::D16_UNORM;
    case DXGI_FORMAT_R8G8B8A8_TYPELESS: return plume::RenderFormat::R8G8B8A8_TYPELESS;
    case DXGI_FORMAT_R8G8B8A8_UNORM:    return plume::RenderFormat::R8G8B8A8_UNORM;
    case DXGI_FORMAT_R8G8B8A8_UINT:     return plume::RenderFormat::R8G8B8A8_UINT;
    case DXGI_FORMAT_R8G8B8A8_SNORM:    return plume::RenderFormat::R8G8B8A8_SNORM;
    case DXGI_FORMAT_R8G8B8A8_SINT:     return plume::RenderFormat::R8G8B8A8_SINT;
    case DXGI_FORMAT_R16G16_TYPELESS: return plume::RenderFormat::R16G16_TYPELESS;
    case DXGI_FORMAT_R16G16_FLOAT:    return plume::RenderFormat::R16G16_FLOAT;
    case DXGI_FORMAT_R16G16_UNORM:    return plume::RenderFormat::R16G16_UNORM;
    case DXGI_FORMAT_R16G16_UINT:     return plume::RenderFormat::R16G16_UINT;
    case DXGI_FORMAT_R16G16_SNORM:    return plume::RenderFormat::R16G16_SNORM;
    case DXGI_FORMAT_R16G16_SINT:     return plume::RenderFormat::R16G16_SINT;
    case DXGI_FORMAT_R32_TYPELESS: return plume::RenderFormat::R32_TYPELESS;
    case DXGI_FORMAT_R32_FLOAT:    return plume::RenderFormat::R32_FLOAT;
    case DXGI_FORMAT_R32_UINT:     return plume::RenderFormat::R32_UINT;
    case DXGI_FORMAT_R32_SINT:     return plume::RenderFormat::R32_SINT;
    case DXGI_FORMAT_R8G8_TYPELESS: return plume::RenderFormat::R8G8_TYPELESS;
    case DXGI_FORMAT_R8G8_UNORM:    return plume::RenderFormat::R8G8_UNORM;
    case DXGI_FORMAT_R8G8_UINT:     return plume::RenderFormat::R8G8_UINT;
    case DXGI_FORMAT_R8G8_SNORM:    return plume::RenderFormat::R8G8_SNORM;
    case DXGI_FORMAT_R8G8_SINT:     return plume::RenderFormat::R8G8_SINT;
    case DXGI_FORMAT_R16_TYPELESS: return plume::RenderFormat::R16_TYPELESS;
    case DXGI_FORMAT_R16_FLOAT:    return plume::RenderFormat::R16_FLOAT;
    case DXGI_FORMAT_R16_UNORM:    return plume::RenderFormat::R16_UNORM;
    case DXGI_FORMAT_R16_UINT:     return plume::RenderFormat::R16_UINT;
    case DXGI_FORMAT_R16_SNORM:    return plume::RenderFormat::R16_SNORM;
    case DXGI_FORMAT_R16_SINT:     return plume::RenderFormat::R16_SINT;
    case DXGI_FORMAT_R8_TYPELESS: return plume::RenderFormat::R8_TYPELESS;
    case DXGI_FORMAT_R8_UNORM:    return plume::RenderFormat::R8_UNORM;
    case DXGI_FORMAT_R8_UINT:     return plume::RenderFormat::R8_UINT;
    case DXGI_FORMAT_R8_SNORM:    return plume::RenderFormat::R8_SNORM;
    case DXGI_FORMAT_R8_SINT:     return plume::RenderFormat::R8_SINT;
    case DXGI_FORMAT_B8G8R8A8_UNORM: return plume::RenderFormat::B8G8R8A8_UNORM;
    case DXGI_FORMAT_B5G6R5_UNORM:   return plume::RenderFormat::B5G6R5_UNORM;
    case DXGI_FORMAT_B5G5R5A1_UNORM: return plume::RenderFormat::B5G5R5A1_UNORM;
    case DXGI_FORMAT_BC1_TYPELESS:  return plume::RenderFormat::BC1_TYPELESS;
    case DXGI_FORMAT_BC1_UNORM:     return plume::RenderFormat::BC1_UNORM;
    case DXGI_FORMAT_BC1_UNORM_SRGB: return plume::RenderFormat::BC1_UNORM_SRGB;
    case DXGI_FORMAT_BC2_TYPELESS:  return plume::RenderFormat::BC2_TYPELESS;
    case DXGI_FORMAT_BC2_UNORM:     return plume::RenderFormat::BC2_UNORM;
    case DXGI_FORMAT_BC2_UNORM_SRGB: return plume::RenderFormat::BC2_UNORM_SRGB;
    case DXGI_FORMAT_BC3_TYPELESS:  return plume::RenderFormat::BC3_TYPELESS;
    case DXGI_FORMAT_BC3_UNORM:     return plume::RenderFormat::BC3_UNORM;
    case DXGI_FORMAT_BC3_UNORM_SRGB: return plume::RenderFormat::BC3_UNORM_SRGB;
    case DXGI_FORMAT_BC4_TYPELESS: return plume::RenderFormat::BC4_TYPELESS;
    case DXGI_FORMAT_BC4_UNORM:    return plume::RenderFormat::BC4_UNORM;
    case DXGI_FORMAT_BC4_SNORM:    return plume::RenderFormat::BC4_SNORM;
    case DXGI_FORMAT_BC5_TYPELESS: return plume::RenderFormat::BC5_TYPELESS;
    case DXGI_FORMAT_BC5_UNORM:    return plume::RenderFormat::BC5_UNORM;
    case DXGI_FORMAT_BC5_SNORM:    return plume::RenderFormat::BC5_SNORM;
    case DXGI_FORMAT_BC6H_TYPELESS: return plume::RenderFormat::BC6H_TYPELESS;
    case DXGI_FORMAT_BC6H_UF16:     return plume::RenderFormat::BC6H_UF16;
    case DXGI_FORMAT_BC6H_SF16:     return plume::RenderFormat::BC6H_SF16;
    case DXGI_FORMAT_BC7_TYPELESS:  return plume::RenderFormat::BC7_TYPELESS;
    case DXGI_FORMAT_BC7_UNORM:     return plume::RenderFormat::BC7_UNORM;
    case DXGI_FORMAT_BC7_UNORM_SRGB: return plume::RenderFormat::BC7_UNORM_SRGB;
    case DXGI_FORMAT_UNKNOWN: default: return plume::RenderFormat::UNKNOWN;
    }
}

std::vector<MeshResource*> loadMirageTerrainModel(hl::hh::mirage::terrain_model& terrainModel, bool instanced) {
    ShaderResource* shader = Graphics::instance->getShaderResource("basic");
    ShaderResource* textureShader = Graphics::instance->getShaderResource("texture_basic");
	if (instanced) {
        shader = Graphics::instance->getShaderResource("instance");
		textureShader = Graphics::instance->getShaderResource("texture_instance");
    }

    auto& includeManager = Application::instance->includeManager;
    std::vector<MeshResource*> meshResources{};
    for (auto& mesh : terrainModel.meshGroups[0].opaq) {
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
        std::filesystem::path materialPath{ includeManager.getFilepath(mesh.material.name() + ".material") };
        if (std::filesystem::exists(materialPath)) {
            std::filesystem::path diffusePath{};
            hl::hh::mirage::material material{ materialPath.wstring() };
            for (auto& tex : material.texset) {
                if (tex.type == "diffuse") {
                    diffusePath = includeManager.getFilepath(tex.texName + ".dds");
                    break;
                }
            }

            if (std::filesystem::exists(diffusePath)) {
                FILE* file = fopen(diffusePath.string().c_str(), "rb");
                char signature[4];
                fread(signature, sizeof(signature), 1, file);
                fclose(file);
                if (memcmp(signature, "NTSI", 4) == 0)
                    printf("Streamed texture: %s\n", diffusePath.string().c_str());
                else {
                    if (auto* texture = Graphics::instance->getTextureResource(diffusePath.string().c_str()))
                        textureResources.push_back(texture);
                    else {
                        dds::Image image;
                        dds::ReadResult result = dds::readFile(diffusePath.string(), &image);

                        if (result == dds::ReadResult::Success) {
                            std::vector<std::pair<void*, size_t>> mips{};

                            for (auto& mip : image.mipmaps)
                                mips.emplace_back(mip.data(), mip.size_bytes());

                            textureResources.push_back(
                            Graphics::instance->registerTextureResource(diffusePath.stem().string().c_str(),
                            {
                                .mipmaps = mips,
                                .width = image.width,
                                .height = image.height,
                                .textureFormat = toPlume(image.format),
                                .textureDimension = plume::RenderTextureDimension::TEXTURE_2D
                            }));
                        }
                    }
                }
            }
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
                .textures = textureResources
			}
		));
    }

    return meshResources;
}

