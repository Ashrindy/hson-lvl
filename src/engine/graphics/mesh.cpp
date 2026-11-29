#include "mesh.h"
#include "graphics.h"
#include "helpers.h"

void MeshResource::init(const MeshDescription& description, RenderContext& renderContext) {
    vertices = description.vertices;
    vertexCount = description.vertexCount;
    vertexLayout = description.vertexLayout;
    
    vertexStride = description.vertexStride;
    if (vertexStride == -1)
        vertexStride = getStride(vertexLayout);

    inputSlots = description.inputSlots;
    if (inputSlots.size() == 0)
        inputSlots.emplace_back(0, vertexStride);

    const unsigned int verticesSize = vertexCount * vertexStride;
    vertexBuffer = createBuffer(renderContext, vertices, verticesSize);
    vertexBufferView = plume::RenderVertexBufferView{ { vertexBuffer.get() }, verticesSize };

    int positionOffset{ 0 };
    for (auto& element : vertexLayout) {
        if (strcmp(element.semanticName, "POSITION") == 0) {
            positionOffset = element.alignedByteOffset;
            break;
        }
    }

    aabb.calc(vertices, vertexCount, vertexStride, positionOffset);

    indices = description.indices;
    indexCount = description.indexCount;

    const unsigned int indicesSize = indexCount * sizeof(unsigned short);
    indexBuffer = createBuffer(renderContext, indices, indicesSize);
    indexBufferView = plume::RenderIndexBufferView{ { indexBuffer.get() }, indicesSize, plume::RenderFormat::R16_UINT };

    shaderResource = description.shaderResource;
    
    std::vector<plume::RenderInputSlot> finalInputSlots{};
    finalInputSlots.insert(finalInputSlots.end(), inputSlots.begin(), inputSlots.end());
    if (shaderResource->extraInputSlots.size() > 0)
        finalInputSlots.insert(finalInputSlots.end(), shaderResource->extraInputSlots.begin(), shaderResource->extraInputSlots.end());
    inputSlots = finalInputSlots;

    std::vector<plume::RenderInputElement> finalLayout{};
    finalLayout.insert(finalLayout.end(), vertexLayout.begin(), vertexLayout.end());
    if (shaderResource->extraElements.size() > 0)
        finalLayout.insert(finalLayout.end(), shaderResource->extraElements.begin(), shaderResource->extraElements.end());

    plume::RenderGraphicsPipelineDesc pipelineDesc{};
    pipelineDesc.inputSlots = inputSlots.data();
    pipelineDesc.inputSlotsCount = inputSlots.size();
    pipelineDesc.inputElements = finalLayout.data();
    pipelineDesc.inputElementsCount = finalLayout.size();
    pipelineDesc.pipelineLayout = shaderResource->pipelineLayout.get();
    pipelineDesc.vertexShader = shaderResource->vertexShader.get();
    pipelineDesc.pixelShader = shaderResource->pixelShader.get();
    pipelineDesc.renderTargetFormat[0] = plume::RenderFormat::B8G8R8A8_UNORM;
    pipelineDesc.renderTargetBlend[0] = plume::RenderBlendDesc::Copy();
    pipelineDesc.renderTargetCount = 1;
    // Here, no one gets to choose the culling mode..
    pipelineDesc.cullMode = plume::RenderCullMode::BACK;
    pipelineDesc.primitiveTopology = plume::RenderPrimitiveTopology::TRIANGLE_LIST;
    pipelineDesc.depthEnabled = true;
    pipelineDesc.depthFunction = plume::RenderComparisonFunction::LESS;
    pipelineDesc.depthWriteEnabled = true;
    pipelineDesc.depthTargetFormat = plume::RenderFormat::D32_FLOAT;

    pipeline = renderContext.device->createGraphicsPipeline(pipelineDesc);
}

void MeshResource::shutdown() {
    pipeline.reset();
    vertexBuffer.reset();
    indexBuffer.reset();
}
