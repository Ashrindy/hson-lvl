#pragma once
#include "mesh.h"
#include "aabb.h"

struct ModelInstance {
    glm::mat4x4 worldMatrix;
};

struct ModelDescription {
    std::vector<MeshResource*> meshResources{};
    std::vector<ModelInstance> instances{};
};

class Model {
public:
    std::vector<MeshResource*> meshResources{};
    std::vector<std::vector<AABB>> meshAabbs{};
    std::vector<ModelInstance> instances{};

    std::unique_ptr<plume::RenderBuffer> instanceDataBuffer{};
    plume::RenderVertexBufferView instanceDataBufferView{};

    bool visible{ true };

    void init(const ModelDescription& description, RenderContext& renderContext);
};
