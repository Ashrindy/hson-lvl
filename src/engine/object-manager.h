#pragma once
#include <hedgelib/hh/hl_hh_gedit.h>
#include <hedgelib/sets/hl_set_obj_type.h>
#include "graphics/model.h"
#include "../io/ifile.h"
#include "../io/idirectory.h"

class ObjectLayer;

class Object {
public:
    hl::guid guid{};
    Model* model{ nullptr };
    Object* parent{ nullptr };
    std::vector<Object*> children{};
    std::string parentLayerName{};
    glm::mat4x4 localMatrix{ 1 };
    glm::mat4x4 worldMatrix{ 1 };

    void create(const std::string& layerName, const hl::guid& guid);
    void resolve();
    ObjectLayer& getLayer();
    inline bool hasParent() const { return parent; }
    glm::mat4x4 getAbsoluteMatrix();
};

class ObjectLayer {
public:
    hl::hson::project hson{};
    std::unordered_map<hl::guid, std::unique_ptr<Object>> objects{};

    void loadHson(IFile* file);
};

class ObjectManager {
public:
    std::unordered_map<std::string, ObjectLayer> layers{};

    void loadHsonSet(IFile* file);
    void loadSets(IDirectory* directory);
    inline void loadSets(const std::filesystem::path& path) {
        auto dir = IDirectory::getDirectory(path);
        loadSets(dir.get());
    }
};
