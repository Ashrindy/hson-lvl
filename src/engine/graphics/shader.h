#pragma once
#include <plume_render_interface.h>
#include "buffer.h"

struct ShaderDescription {
    unsigned char* vertexShaderData{ nullptr };
    size_t vertexShaderSize{ 0 };
    unsigned char* pixelShaderData{ nullptr };
    size_t pixelShaderSize{ 0 };
    unsigned char* computeShaderData{ nullptr };
    size_t computeShaderSize{ 0 };
    std::vector<std::vector<plume::RenderDescriptorRange>> descriptorSetDescs{};
    std::vector<plume::RenderPushConstantRange> pushConstantDescs{};
    std::vector<plume::RenderInputSlot> extraInputSlots{};
    std::vector<plume::RenderInputElement> mainElements{};
    std::vector<plume::RenderInputElement> extraElements{};
};

struct RenderContext;

class ShaderResource {
public:
    std::unique_ptr<plume::RenderShader> vertexShader{};
    std::unique_ptr<plume::RenderShader> pixelShader{};
    std::unique_ptr<plume::RenderShader> computeShader{};

    std::vector<plume::RenderDescriptorSetDesc> descriptorDescs{};
    std::vector<std::vector<plume::RenderDescriptorRange>> descriptorDescsAllocations{};
    std::vector<plume::RenderInputElement> mainElements{};
    std::vector<plume::RenderInputElement> extraElements{};
    std::vector<Buffer> pushConstants{};
    std::vector<plume::RenderInputSlot> extraInputSlots{};
    std::unique_ptr<plume::RenderPipelineLayout> pipelineLayout{};

    void init(const ShaderDescription& description, RenderContext& renderContext);
    void shutdown();
};
