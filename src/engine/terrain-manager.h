#pragma once
#include "graphics/model.h"
#include "../io/directory.h"

struct TerrainInstance {
    std::string name{};
    Model* model{ nullptr };

    void setPosition(const glm::vec3& position);
    glm::vec3 getPosition();
};

struct TerrainSet {
    std::string name{};
    std::vector<TerrainInstance> instances{};
    TimeMeasure<> loadTime{};
    bool visible{ true };

    void setVisible(bool visiblity);
};

class TerrainManager {
public:
    std::vector<TerrainSet> terrainSets{};
    TimeMeasure<> loadTime{};
    TimeMeasure<> densityLoadTime{};

    void init();
    void loadPointcloudModel(IFile* file);
    void loadDensity(IDirectory* path);
    inline void loadDensity(const std::filesystem::path& path) {
        auto dir = IDirectory::getDirectory(path);
        loadDensity(dir.get());
    }
    void loadHE2DynamicSector(IDirectory* path);
    inline void loadHE2DynamicSector(const std::filesystem::path& path) {
        auto dir = IDirectory::getDirectory(path);
        loadHE2DynamicSector(dir.get());
    }
    void loadHE2SimpleSector(IDirectory* path);
    inline void loadHE2SimpleSector(const std::filesystem::path& path) {
        auto dir = IDirectory::getDirectory(path);
        loadHE2SimpleSector(dir.get());
    }
    void loadTerrain(IDirectory* path);
    inline void loadTerrain(const std::filesystem::path& path) {
        auto dir = IDirectory::getDirectory(path);
        loadTerrain(dir.get());
    }
};

