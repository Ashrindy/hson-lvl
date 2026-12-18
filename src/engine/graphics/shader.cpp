#include "shader.h"
#include "graphics.h"
#include "helpers.h"

std::unique_ptr<plume::RenderShader> createShader(RenderContext& renderContext, void* data, size_t size) {
    if (!data) return {};

    plume::RenderShaderFormat shaderFormat{ renderContext.renderInterface->getCapabilities().shaderFormat };

    std::unique_ptr<plume::RenderShader> shader{};

    switch (shaderFormat) {
    case plume::RenderShaderFormat::SPIRV:
        shader = renderContext.device->createShader(data, size, "main", shaderFormat);
        break;
    default:
        assert(false && "Unknown shader format");
    }

    return std::move(shader);
}

void ShaderResource::init(const ShaderDescription& description, RenderContext& renderContext) {
    vertexShader = createShader(renderContext, description.vertexShaderData, description.vertexShaderSize);
    pixelShader = createShader(renderContext, description.pixelShaderData, description.pixelShaderSize);
    computeShader = createShader(renderContext, description.computeShaderData, description.computeShaderSize);

    descriptorDescsAllocations = description.descriptorSetDescs;
    for (auto& alloc : descriptorDescsAllocations) {
        auto& desc = descriptorDescs.emplace_back();
        desc.descriptorRangesCount = alloc.size();
        if (desc.descriptorRangesCount > 0)
            desc.descriptorRanges = alloc.data();
    }

    for (auto& desc : description.pushConstantDescs)
        pushConstants.emplace_back(desc.size);

    extraInputSlots = description.extraInputSlots;

    plume::RenderPipelineLayoutDesc pipelineLayoutDesc{};
    pipelineLayoutDesc.allowInputLayout = true;
    pipelineLayoutDesc.descriptorSetDescs = descriptorDescs.data();
    pipelineLayoutDesc.descriptorSetDescsCount = descriptorDescs.size();
    pipelineLayoutDesc.pushConstantRanges = description.pushConstantDescs.data();
    pipelineLayoutDesc.pushConstantRangesCount = description.pushConstantDescs.size();
    pipelineLayout = renderContext.device->createPipelineLayout(pipelineLayoutDesc);

    mainElements = description.mainElements;
    extraElements = description.extraElements;
}

void ShaderResource::shutdown() {
    pipelineLayout.reset();
    vertexShader.reset();
    pixelShader.reset();
    computeShader.reset();
}
