#include "texture.h"
#include "../engine/graphics/graphics.h"
#include "../app.h"
#include <dds.hpp>

struct NTSIHeader {
    unsigned int magic;
    unsigned int version;
    unsigned int unk0;
    unsigned int nameSize;
    unsigned int defaultMipSize;
    unsigned int defaultMipIdx;
};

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

static constexpr const char* getReadResult(dds::ReadResult result) {
    switch (result) {
    case dds::Failure: return "Failure";
    case dds::UnsupportedFormat: return "Unsupported format";
    case dds::NoDx10Header: return "No DX10 header";
    case dds::InvalidSize: return "Invalid size";
    default: return "Unknown error";
    }
}

TextureResource* loadNTSITexture(IFile* file) {
    std::string textureName{ file->getName() };

    NTSIHeader ntsiHeader;
    file->read(&ntsiHeader, sizeof(NTSIHeader), 1);

    char name[0x50];
    file->read(name, ntsiHeader.nameSize, 1);

    auto mips = Application::instance->textureStreamingManager.getImageData(name, textureName);

    file->skip(ntsiHeader.defaultMipSize);

    if (mips.size() != 0) {
        unsigned char ddsHeader[0x94];
        file->read(ddsHeader, sizeof(ddsHeader), 1);

        dds::Image image;
        dds::ReadResult result = dds::readImage(ddsHeader, sizeof(ddsHeader), &image);

        if (result == dds::ReadResult::Success) {
            return Graphics::instance->registerTextureResource(textureName.c_str(),
            {
                .mipmaps = mips,
                .width = image.width,
                .height = image.height,
                .textureFormat = toPlume(image.format),
                .textureDimension = plume::RenderTextureDimension::TEXTURE_2D
            });
        } else {
            ERROR_LOG("(TextureIO) Failed to load NTSI DDS header: %s - %s", textureName.c_str(), getReadResult(result));
        }
    }

    return nullptr;
}

TextureResource* loadDDSTexture(IFile* file) {
    std::string textureName{ file->getName() };

    dds::Image image;
    std::vector<char> fileData = file->getFileData();
    dds::ReadResult result = dds::readImage((unsigned char*)fileData.data(), fileData.size(), &image);

    if (result == dds::ReadResult::Success) {
        TextureDescription textureDesc{};
        textureDesc.width = image.width;
        textureDesc.height = image.height;
        textureDesc.textureFormat = toPlume(image.format);
        textureDesc.textureDimension = plume::RenderTextureDimension::TEXTURE_2D;

        for (auto& mip : image.mipmaps)
            textureDesc.mipmaps.emplace_back(mip.data(), mip.size_bytes());

        return Graphics::instance->registerTextureResource(textureName.c_str(), textureDesc);
    }
    else {
        ERROR_LOG("(TextureIO) Failed to load DDS header: %s - %s", textureName.c_str(), getReadResult(result));
    }

    return nullptr;
}

TextureResource* loadTexture(IFile* file) {
    std::string textureName{ file->getName() };

    if (auto* texture = Graphics::instance->getTextureResource(textureName))
        return texture;

    char signature[4];
    file->read(signature, sizeof(signature), 1, false);
    if (memcmp(signature, "NTSI", 4) == 0) 
        return loadNTSITexture(file);
    else
        return loadDDSTexture(file);

    return nullptr;
}
