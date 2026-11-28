#pragma once
#include <plume_render_interface.h>
#include "buffer.h"

struct ShaderDescription {
    unsigned char* vertexShaderData{ nullptr };
    size_t vertexShaderSize{ 0 };
    unsigned char* pixelShaderData{ nullptr };
    size_t pixelShaderSize{ 0 };
    std::vector<plume::RenderDescriptorSetDesc> descriptorSetDescs{};
    std::vector<plume::RenderPushConstantRange> pushConstantDescs{};
    std::vector<plume::RenderInputSlot> inputSlots{};
};

struct RenderContext;

class ShaderResource {
public:
    std::unique_ptr<plume::RenderShader> vertexShader{};
    std::unique_ptr<plume::RenderShader> pixelShader{};

    std::vector<std::unique_ptr<plume::RenderDescriptorSet>> descriptors{};
    std::vector<Buffer> pushConstants{};
    std::vector<plume::RenderInputSlot> inputSlots{};
    std::unique_ptr<plume::RenderPipelineLayout> pipelineLayout{};

    void init(const ShaderDescription& description, RenderContext& renderContext);
    void shutdown();
};
