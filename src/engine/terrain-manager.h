#pragma once
#include "graphics/model.h"

struct TerrainInstance {
    std::string name{};
    Model* model{ nullptr };
    unsigned int instanceIndex{ 0 };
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
    void load(const std::filesystem::path& path);
    void loadFolder(const std::filesystem::path& path);
};

