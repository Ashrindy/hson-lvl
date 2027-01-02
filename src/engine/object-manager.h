#pragma once
#include <hedgelib/hh/hl_hh_gedit.h>
#include <hedgelib/sets/hl_set_obj_type.h>
#include "graphics/model.h"
#include "../io/ifile.h"
#include "../io/idirectory.h"
#include "primitive-shapes-manager.h"

class ObjectLayer;

class Object {
public:
    struct VisualModel {
        Model* model{ nullptr };
        glm::mat4x4 modelOffsetMatrix{ 1 };
        std::string instanceName{};
        glm::vec4 color{ 1 };
    };

    struct VisualPrimitive {
        Primitive* primitive{ nullptr };
        glm::mat4x4 offsetMatrix{ 1 };
        std::string instanceName{};
    };

    hl::guid guid{};
    std::unordered_map<std::string, VisualModel> visualModels{};
    std::unordered_map<std::string, VisualPrimitive> visualPrimitives{};
    Object* parent{ nullptr };
    std::vector<Object*> children{};
    std::string parentLayerName{};
    glm::mat4x4 localMatrix{ 1 };
    glm::mat4x4 modelOffsetMatrix{ 1 };
    glm::mat4x4 worldMatrix{ 1 };
    bool resolved{ false };

    void create(const std::string& layerName, const hl::guid& guid);
    void resolve();
    ObjectLayer& getLayer();
    inline bool hasParent() const { return parent; }
    glm::mat4x4 getAbsoluteMatrix();
    void updateLocalMatrix();
    inline void updateWorldMatrix() { worldMatrix = getAbsoluteMatrix(); }
    void updateModelInstances();
    void setPosition(const glm::vec3& position);
    inline glm::vec3 getPosition() const { return worldMatrix[3]; }
    void setRotation(const glm::quat& rotation);
    inline void setRotation(const glm::vec3& rotation) { setRotation(glm::quat{ glm::radians(rotation) }); }
    inline glm::quat getRotation() const { return glm::quat_cast(worldMatrix); }
    inline glm::vec3 getEulerAngles() const { return glm::eulerAngles(getRotation()); }
    void setWorldMatrix(const glm::mat4& worldMatrix);
    glm::mat4 getWorldMatrix() const;
    void addVisual(const std::string& name, const std::string& modelName, const glm::mat4x4& offsetMatrix, const glm::vec4& color);
    void setVisualModel(const std::string& name, const std::string& modelName);
    void setVisualMatrix(const std::string& name, const glm::mat4x4& offsetMatrix);
    void setVisualColor(const std::string& name, const glm::vec4& color);
    void removeVisual(const std::string& name);
    inline bool hasVisual(const std::string& name) const {
        return visualModels.contains(name);
    }
    void clearVisuals();
    void addPrimitiveCube(const std::string& name, const Primitive::CubeInfo& cubeInfo, const glm::vec4& color, const glm::mat4x4& offsetMatrix = { 1 });
    void setPrimitiveCubeInfo(const std::string& name, const Primitive::CubeInfo& cubeInfo);
    void addPrimitiveSphere(const std::string& name, const Primitive::SphereInfo& cubeInfo, const glm::vec4& color, const glm::mat4x4& offsetMatrix = { 1 });
    void setPrimitiveSphereInfo(const std::string& name, const Primitive::SphereInfo& cubeInfo);
    void addPrimitiveCylinder(const std::string& name, const Primitive::CylinderInfo& cubeInfo, const glm::vec4& color, const glm::mat4x4& offsetMatrix = { 1 });
    void setPrimitiveCylinderInfo(const std::string& name, const Primitive::CylinderInfo& cubeInfo);
    void removePrimitive(const std::string& name);
    Primitive::Type getPrimitiveType(const std::string& name);
    const glm::vec4& getPrimitiveColor(const std::string& name);
    void setPrimitiveMatrix(const std::string& name, const glm::mat4x4& offsetMatrix);
    inline bool hasPrimitive(const std::string& name) const {
        return visualPrimitives.contains(name);
    }
    hl::hson::object& getHsonObject();
    inline std::string getDisplayName() {
        return getHsonObject().name.value_or("NoName");
    }
};

class ObjectLayer {
public:
    hl::hson::project hson{};
    std::filesystem::path filepath{};
    std::unordered_map<hl::guid, std::unique_ptr<Object>> objects{};
    std::unordered_map<std::string, std::vector<Object*>> objectsByType{};
    TimeMeasure<> fileParseTime{};
    TimeMeasure<> loadTime{};

    void loadHson(const std::string& name, hl::hson::project& hson);
    inline void loadHson(IFile* file) {
        filepath = file->getFullPath();
        auto filedata = file->getFileData();
        hl::hson::project hsonProj{};
        hsonProj.parse(filedata.data(), filedata.size());
        loadHson(file->getName(), hsonProj);
    }
    void loadGedit(IFile* file);
    inline Object* getObject(const hl::guid& guid) { 
        if (objects.contains(guid)) return objects[guid].get(); 
        return nullptr;
    }
};

class ObjectManager {
public:
    std::unordered_map<std::string, ObjectLayer> layers{};
    std::unordered_map<hl::guid, Object*> objects{};
    std::unordered_map<std::string, std::vector<Object*>> objectsByType{};
    TimeMeasure<> loadTime{};

    void loadHsonSet(IFile* file);
    void loadGeditSet(IFile* file);
    std::vector<std::string> loadSets(IDirectory* directory);
    inline std::vector<std::string> loadSets(const std::filesystem::path& path) {
        auto dir = IDirectory::getDirectory(path);
        return loadSets(dir.get());
    }
    inline Object* getObject(const hl::guid& guid) { 
        if (objects.contains(guid))
            return objects[guid];
        return nullptr;
    }
    inline Object* getObjectByType(const std::string& type) {
        if (objectsByType.contains(type))
            return objectsByType[type][0];
        return nullptr;
    }
};
