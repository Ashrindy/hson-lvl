#include "shader.h"
#include "graphics.h"
#include "helpers.h"

std::unique_ptr<plume::RenderShader> createShader(RenderContext& renderContext, void* data, size_t size) {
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

    for (auto& desc : description.descriptorSetDescs)
        descriptors.push_back(std::move(renderContext.device->createDescriptorSet(desc)));

    for (auto& desc : description.pushConstantDescs)
        pushConstants.emplace_back(desc.size);

    extraInputSlots = description.extraInputSlots;

    plume::RenderPipelineLayoutDesc pipelineLayoutDesc{};
    pipelineLayoutDesc.allowInputLayout = true;
    pipelineLayoutDesc.descriptorSetDescs = description.descriptorSetDescs.data();
    pipelineLayoutDesc.descriptorSetDescsCount = description.descriptorSetDescs.size();
    pipelineLayoutDesc.pushConstantRanges = description.pushConstantDescs.data();
    pipelineLayoutDesc.pushConstantRangesCount = description.pushConstantDescs.size();
    pipelineLayout = renderContext.device->createPipelineLayout(pipelineLayoutDesc);

    extraElements = description.extraElements;
}

void ShaderResource::shutdown() {
    pipelineLayout.reset();
    vertexShader.reset();
    pixelShader.reset();
    descriptors.clear();
}
