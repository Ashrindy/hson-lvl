#pragma once
#include "graphics/mesh.h"
#include "graphics/model.h"

class Primitive {
public:
    enum class Type {
        CUBE,
        SPHERE,
        CYLINDER
    };

    struct CubeInfo {
        glm::vec3 size{ 1 };
    };

    struct SphereInfo {
        float radius{ 1 };
    };

    struct CylinderInfo {
        float radius{ 1 };
        float height{ 1 };
    };

    union ShapeInfo {
        CubeInfo cubeInfo;
        SphereInfo sphereInfo;
        CylinderInfo cylinderInfo;
    };

    Type type{ Type::CUBE };
    ShapeInfo shapeInfo{};
    glm::mat4x4 worldMatrix{ 1 };
    glm::vec4 color{ 1 };

    glm::mat4x4 computeFinalMatrix();
};

class PrimitiveShapesManager {
public:
    Model* cubeModel{ nullptr };
    Model* sphereModel{ nullptr };
    Model* cylinderModel{ nullptr };
    std::unordered_map<std::string, std::unique_ptr<Primitive>> primitives{};

    void init();
    Primitive* addPrimitive(const std::string& name, const glm::mat4x4& worldMatrix, const glm::vec4& color);
    void removePrimitive(const std::string& name);
    void setWorldMatrix(const std::string& name, const glm::mat4x4& worldMatrix);
    Primitive* addCube(const std::string& name, const Primitive::CubeInfo& info, const glm::mat4x4& worldMatrix, const glm::vec4& color);
    void removeCube(const std::string& name);
    void setCubeInfo(const std::string& name, const Primitive::CubeInfo& info);
    Primitive* addSphere(const std::string& name, const Primitive::SphereInfo& info, const glm::mat4x4& worldMatrix, const glm::vec4& color);
    void removeSphere(const std::string& name);
    void setSphereInfo(const std::string& name, const Primitive::SphereInfo& info);
    Primitive* addCylinder(const std::string& name, const Primitive::CylinderInfo& info, const glm::mat4x4& worldMatrix, const glm::vec4& color);
    void removeCylinder(const std::string& name);
    void setCylinderInfo(const std::string& name, const Primitive::CylinderInfo& info);
};
