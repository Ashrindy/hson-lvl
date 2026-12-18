#pragma once
#include "shader.h"

struct ComputeDescription {
    ShaderResource* shaderResource{ nullptr };
    std::vector<plume::RenderBuffer*> buffers{};
    uint32_t threadGroupSizeX{ 1 };
    uint32_t threadGroupSizeY{ 1 };
    uint32_t threadGroupSizeZ{ 1 };
};

class Compute {
public:
    ShaderResource* shaderResource{ nullptr };
    std::unique_ptr<plume::RenderPipeline> pipeline{};
    std::vector<std::unique_ptr<plume::RenderDescriptorSet>> descriptors{};

    void init(const ComputeDescription& description, RenderContext& renderContext);
    void shutdown();
};
