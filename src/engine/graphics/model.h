#pragma once
#include "mesh.h"

struct ModelInstance {
    glm::mat4x4 worldMatrix;
};

struct ModelDescription {
    MeshResource* meshResource{ nullptr };
    std::vector<ModelInstance> instances{};
};

class Model {
public:
    MeshResource* meshResource{ nullptr };
    std::vector<ModelInstance> instances{};

    std::unique_ptr<plume::RenderBuffer> instanceDataBuffer{};
    plume::RenderVertexBufferView instanceDataBufferView{};

    void init(const ModelDescription& description, RenderContext& renderContext);
};
