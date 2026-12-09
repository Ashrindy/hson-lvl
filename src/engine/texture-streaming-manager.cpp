#include "texture-streaming-manager.h"

#define AT(DATA, OFFSET, TYPE) (TYPE)&DATA[OFFSET]
#define READ(DATA, OFFSET, TYPE) *AT(DATA, OFFSET, TYPE*)

void TextureStreamingManager::registerPackageFolder(const std::filesystem::path& path) {
    if (std::filesystem::exists(path))
        for (auto& x : std::filesystem::directory_iterator{ path })
            if (x.path().extension() == ".ntsp")
                registerPackage(x.path());
}

void TextureStreamingManager::registerPackage(const std::filesystem::path& path) {
    if (!std::filesystem::exists(path)) return;

    INFO_LOG("(TextureStreamingManager) Successfully loaded texture streaming package '%s'", path.string().c_str());

    std::string packageName = path.stem().string();
    if (packages.contains(packageName)) return;

    Package& package = packages[packageName];

    std::error_code mioError;
    package.file = { path.string() };
    if (mioError) return;

    const char* data = package.file.data();

    if (memcmp(data, "PSTN", 4) != 0) {
        package.file.unmap();
        return;
    }

    // Version
    if (READ(data, 4, int) != 1) {
        package.file.unmap();
        return;
    }

    int textureCount = READ(data, 8, int);
    if (textureCount == 0) {
        package.file.unmap();
        return;
    }

    size_t streamTextureSize{ sizeof(StreamedTexture) * textureCount };
    StreamedTexture* streamTextures = AT(data, 24, StreamedTexture*);

    for (auto x = 0; x < textureCount; x++) {
        auto& streamTexture = streamTextures[x];
        package.streamedTextures[AT(data, streamTexture.namePtr, const char*)] = &streamTexture;
    }

    package.dataBlobInfos = AT(data, 24 + streamTextureSize, DataBlobInfo*);
}

std::vector<std::pair<void*, size_t>> TextureStreamingManager::getImageData(const std::string& packageName, const std::string& textureName) {
    std::vector<std::pair<void*, size_t>> mips{};

    if (!packages.contains(packageName)) return mips;
    auto& package = packages[packageName];

    if (!package.streamedTextures.contains(textureName)) return mips;
    auto& texture = package.streamedTextures[textureName];
    
    const char* data = package.file.data();

    for (int i = texture->blobIndex; i < texture->blobIndex + texture->mipCount; i++) {
        auto& blobInfo = package.dataBlobInfos[i];
        mips.emplace_back(AT(data, blobInfo.dataOffset, void*), blobInfo.dataSize);
    }

    return mips;
}
