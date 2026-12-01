#pragma once
#include <mio/mmap.hpp>

class TextureStreamingManager {
public:
    struct DataBlobInfo {
        uint64_t dataOffset{ 0 };
        size_t dataSize{ 0 };
    };

    struct StreamedTexture {
        unsigned int nameHash;
        unsigned int blobIndex;
        unsigned int mipCount;
        unsigned short width, height;
        uint64_t namePtr;
    };

    struct Package {
        mio::mmap_source file;
        std::unordered_map<std::string, StreamedTexture*> streamedTextures{};
        DataBlobInfo* dataBlobInfos{ nullptr };
    };

    std::unordered_map<std::string, Package> packages{};

    void registerPackageFolder(const std::filesystem::path& path);
    void registerPackage(const std::filesystem::path& path);
    std::vector<std::pair<void*, size_t>> getImageData(const std::string& packageName, const std::string& textureName);
};
