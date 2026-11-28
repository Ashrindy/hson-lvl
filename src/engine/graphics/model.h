#pragma once
#include "mesh.h"

class Model {
public:
    struct Instance {
        glm::mat4x4 worldMatrix;
    };

    MeshResource* meshResource{ nullptr };
    std::vector<Instance> instances{};

    std::unique_ptr<plume::RenderBuffer> instanceDataBuffer{};
    plume::RenderVertexBufferView instanceDataBufferView{};
};
