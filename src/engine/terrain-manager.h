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
    bool visible{ true };

    void setVisible(bool visiblity);
};

class TerrainManager {
public:
    std::vector<TerrainSet> terrainSets{};

    void init();
    void load(IFile* file);
    void loadDir(IDirectory* path);
    inline void loadDir(const std::filesystem::path& path) {
        auto dir = IDirectory::getDirectory(path);
        loadDir(dir.get());
    }
};

