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
    glm::mat4x4 modelOffsetMatrix{ 1 };
    glm::mat4x4 worldMatrix{ 1 };

    void create(const std::string& layerName, const hl::guid& guid);
    void resolve();
    ObjectLayer& getLayer();
    inline bool hasParent() const { return parent; }
    glm::mat4x4 getAbsoluteMatrix();
    void updateLocalMatrix();
    inline void updateWorldMatrix() { worldMatrix = getAbsoluteMatrix(); }
    void updateModelInstance();
    void setPosition(const glm::vec3& position);
    inline glm::vec3 getPosition() const { return worldMatrix[3]; }
    void setRotation(const glm::quat& rotation);
    inline glm::quat getRotation() const { return glm::quat_cast(worldMatrix); }
    inline glm::vec3 getEulerAngles() const { return glm::eulerAngles(getRotation()); }
    void setModel(const std::string& modelName);
    hl::hson::object& getHsonObject();
};

class ObjectLayer {
public:
    hl::hson::project hson{};
    std::unordered_map<hl::guid, std::unique_ptr<Object>> objects{};

    void loadHson(IFile* file);
    inline Object* getObject(const hl::guid& guid) { 
        if (objects.contains(guid)) return objects[guid].get(); 
        return nullptr;
    }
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
