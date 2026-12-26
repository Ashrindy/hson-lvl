#pragma once
#include "mesh.h"
#include "aabb.h"

struct ModelInstance {
    glm::mat4x4 worldMatrix;
    glm::vec4 color{ 1 };
};

struct ModelDescription {
    std::vector<MeshResource*> meshResources{};
    std::unordered_map<std::string, ModelInstance> instances{};
    bool instanced{ false };
};

class Model {
public:
    struct InstanceInfo {
        unsigned int bufferIndex{ 0 };
        bool visible{ true };
        std::vector<AABB> aabbs{};
    };

    size_t lodCount{ 0 };
    std::vector<MeshResource*> meshResources{};
    std::unordered_map<std::string, ModelInstance> instances{};
    std::unordered_map<std::string, InstanceInfo> instanceInfos{};
    std::vector<ModelInstance> instanceBuffer{};
    ModelInstance* instanceData{ nullptr };

    std::unique_ptr<plume::RenderBuffer> instanceDataBuffer{};
    plume::RenderVertexBufferView instanceDataBufferView{};
    bool initializedInstanced{ false };
    bool instanceBufferDirty{ false };

    bool visible{ true };

    void init(const ModelDescription& description, RenderContext& renderContext);
    void updateInstanceBuffer(RenderContext& context);
    void updateGPUInstanceBuffer();
    void updateGPUInstanceBuffer(unsigned int index);
    void createInstanceBuffer();
    void setWorldMatrix(const std::string& name, const glm::mat4x4& worldMatrix);
    void setColor(const std::string& name, const glm::vec4& color);
    void addInstance(const std::string& name, const glm::mat4x4& worldMatrix, const glm::vec4& color);
    inline void addInstance(const std::string& name, const glm::mat4x4& worldMatrix) {
        addInstance(name, worldMatrix, glm::vec4{ 1 });
    }
    void addInstances(const std::unordered_map<std::string, ModelInstance>& instances);
    void removeInstance(const std::string& name);
    const glm::mat4x4& getWorldMatrix(const std::string& name);
    void setVisibility(const std::string& name, bool visible);
    void changeInstanceName(const std::string& oldName, const std::string& newName);
    inline bool isInstanced() const {
        return initializedInstanced;
    }
};
