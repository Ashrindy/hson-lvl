#pragma once
#include "mesh.h"
#include "aabb.h"

struct ModelInstance {
    glm::mat4x4 worldMatrix;
};

struct ModelDescription {
    std::vector<MeshResource*> meshResources{};
    std::unordered_map<std::string, ModelInstance> instances{};
};

class Model {
public:
    std::vector<MeshResource*> meshResources{};
    std::vector<std::vector<AABB>> meshAabbs{};
    std::unordered_map<std::string, ModelInstance> instances{};
    std::unordered_map<std::string, unsigned int> instanceIndices{};
    std::vector<ModelInstance> instanceBuffer{};

    std::unique_ptr<plume::RenderBuffer> instanceDataBuffer{};
    plume::RenderVertexBufferView instanceDataBufferView{};

    bool visible{ true };

    void init(const ModelDescription& description, RenderContext& renderContext);
    void updateInstanceBuffer(RenderContext& context);
    void updateGPUInstanceBuffer();
    void updateGPUInstanceBuffer(unsigned int index);
    void createInstanceBuffer();
    void setWorldMatrix(const std::string& name, const glm::mat4x4& worldMatrix);
    void addInstance(const std::string& name, const glm::mat4x4& worldMatrix);
    void removeInstance(const std::string& name);
    const glm::mat4x4& getWorldMatrix(const std::string& name);
};
