#include "mirage-model.h"
#include "texture.h"
#include "../app.h"
#include "../engine/graphics/graphics.h"
#include "../engine/graphics/helpers.h"
#include <hedgelib/materials/hl_hh_material.h>
#include "hedgelib-helpers.h"
#include "needle-archive.h"
#include "file.h"
#include "memory-file.h"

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

std::vector<std::vector<hl::hh::mirage::mesh_group>> loadMeshGroups(IFile* file) {
	std::vector<std::vector<char>> modelData{};

    char signature[8];
    file->read(signature, sizeof(signature), 1, false);
    if (memcmp(signature, "NEDARCV1", 8) == 0)
        modelData = loadNeedleArchive(file);
    else
        modelData.emplace_back() = file->getFileData();

	std::vector<std::vector<hl::hh::mirage::mesh_group>> retData{};
    MemoryFile memFile{ modelData[0] };
    if (isTerrainModel(&memFile)) {
		for (auto& lodData : modelData) {
			LOAD_HEDGELIB_FORMAT(hl::hh::mirage::terrain_model, terrainModel, lodData.data());
        	retData.emplace_back() = std::move(terrainModel.meshGroups);
		}
    }
    else {
		for (auto& lodData : modelData) {
        	LOAD_HEDGELIB_FORMAT(hl::hh::mirage::skeletal_model, skeletalModel, lodData.data());
        	retData.emplace_back() = std::move(skeletalModel.meshGroups);
		}
    }

	return retData;
}

// REFACTOR ALL THIS. THIS IS DISGUSTING, THIS IS VERY BAD.
inline std::vector<TextureResource*> loadMirageMaterial(IFile* file, bool& backculling, bool& isMask) {
    std::vector<TextureResource*> textureResources;

    std::vector<char> fileData = file->getFileData();
    LOAD_HEDGELIB_FORMAT(hl::hh::mirage::material, material, fileData.data());
	backculling = !material.noBackfaceCulling;

	isMask = material.shader.name() == "Common_dpnm" || material.shader.name() == "Common_dm";

    for (auto& tex : material.texset) {
        if (tex.type == "diffuse") {
    		std::string diffuseFilename{};
            diffuseFilename = tex.texName + ".dds";

			if (auto textureFile = Application::instance->includeManager.getFile(diffuseFilename))
				if (auto* texture = loadTexture(textureFile.get()))
					textureResources.push_back(texture);

			if (!isMask)
            	break;
        }
    }
    
    return textureResources;
}

void loadMeshSlot(const hl::hh::mirage::mesh& mesh, ShaderResource* shader, ShaderResource* textureShader, ShaderResource* textureMaskShader, std::vector<MeshResource*>& meshResources, bool translucency) {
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
		float* posZ = (float*)&vertices[(x * stride) + positionOffset + 8];
		(*posZ) *= -1;
	}

    size_t indicesSize = mesh.faces.size() * sizeof(unsigned short);
    unsigned short* indices = new unsigned short[indicesSize];
    memcpy(indices, mesh.faces.data(), indicesSize);

	MeshDescription meshDesc {
		.vertices = vertices,
		.vertexCount = mesh.vertexCount,
		.vertexLayout = vertexLayout,
		.vertexStride = stride,
		.indices = indices,
		.indexCount = mesh.faces.size(),
	};

	bool isMask{ false };
    if (auto materialFile = Application::instance->includeManager.getFile(mesh.material.name() + ".material"))
        meshDesc.textures = loadMirageMaterial(materialFile.get(), meshDesc.enableBackCulling, isMask);

	meshDesc.enableAlphaBlending = translucency;
	if (isMask)
		meshDesc.shaderResource = meshDesc.textures.size() == 0 ? shader : textureMaskShader;
	else
		meshDesc.shaderResource = meshDesc.textures.size() == 0 ? shader : textureShader;

	meshResources.push_back(Graphics::instance->registerMeshResource(meshDesc));
}

std::vector<std::vector<MeshResource*>> loadMirageModel(const std::vector<std::vector<hl::hh::mirage::mesh_group>>& meshGroups, bool instanced) {
	auto* graphics = Graphics::instance;
    ShaderResource* shader{ nullptr };
    ShaderResource* textureShader{ nullptr };
    ShaderResource* textureMaskShader{ nullptr };
	if (instanced) {
        shader = graphics->getShaderResource("instance");
		textureShader = graphics->getShaderResource("texture_instance");
		textureMaskShader = graphics->getShaderResource("texture_mask_instance");
    } else {
		shader = graphics->getShaderResource("basic");
		textureShader = graphics->getShaderResource("texture_basic");
		textureMaskShader = graphics->getShaderResource("texture_mask_basic");
	}

    std::vector<std::vector<MeshResource*>> meshResources{};
	for (auto& meshGroup : meshGroups) {
		auto& meshResourcesLod = meshResources.emplace_back();
		for (auto& mesh : meshGroup[0].opaq) loadMeshSlot(mesh, shader, textureShader, textureMaskShader, meshResourcesLod, false);
		for (auto& mesh : meshGroup[0].punch) loadMeshSlot(mesh, shader, textureShader, textureMaskShader, meshResourcesLod, true);
		for (auto& mesh : meshGroup[0].trans) loadMeshSlot(mesh, shader, textureShader, textureMaskShader, meshResourcesLod, true);
	} 

    return meshResources;
}

Model* createMirageModel(const std::string& name, IFile* modelFile, const std::function<void(std::unordered_map<std::string, ModelInstance>&, Model*)>& instanceCreation, bool forceInstance) {
	auto meshGroups = loadMeshGroups(modelFile);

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

	instanceCreation(instances, model);

    if (modelExists) {
        model->addInstances(instances);
    }
    else {
		bool instanced = (modelDesc.instances.size() > 1) || forceInstance;
        modelDesc.meshResources = loadMirageModel(meshGroups, instanced);
		modelDesc.instanced = forceInstance;
		model->init(modelDesc, Graphics::instance->renderContext);
	    Graphics::instance->registerModel(name, model);
    }

	return model;
}

Model* createMirageModel(const std::string& name, const std::function<void(std::unordered_map<std::string, ModelInstance>&, Model*)>& instanceCreation, bool forceInstance) {
	auto& includeManager = Application::instance->includeManager;
	Model* model{ nullptr };

	std::unique_ptr<IFile> file{ includeManager.getFile(std::string{ name } + ".terrain-model") };

    if (!file)
        file = includeManager.getFile(std::string{ name } + ".model");

    if (file)
        model = createMirageModel(name, file.get(), instanceCreation, forceInstance);

	return model;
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
