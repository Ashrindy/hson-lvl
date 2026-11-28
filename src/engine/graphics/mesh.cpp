#include "mesh.h"
#include "graphics.h"
#include "helpers.h"

std::unique_ptr<plume::RenderBuffer> createBuffer(RenderContext& renderContext, void* data, size_t size) {
    std::unique_ptr<plume::RenderBuffer> buffer = renderContext.device->createBuffer(plume::RenderBufferDesc::VertexBuffer(size, plume::RenderHeapType::UPLOAD));
    void* bufferData = buffer->map();
    memcpy(bufferData, data, size);
    buffer->unmap();

    return std::move(buffer);
}

void MeshResource::init(const MeshDescription& description, RenderContext& renderContext) {
    vertices = description.vertices;
    vertexCount = description.vertexCount;
    vertexLayout = description.vertexLayout;
    
    vertexStride = description.vertexStride;
    if (vertexStride == -1)
        vertexStride = getStride(vertexLayout);

    const unsigned int verticesSize = vertexCount * vertexStride;
    vertexBuffer = createBuffer(renderContext, vertices, verticesSize);
    vertexBufferView = plume::RenderVertexBufferView{ { vertexBuffer.get() }, verticesSize };

    indices = description.indices;
    indexCount = description.indexCount;

    const unsigned int indicesSize = indexCount * sizeof(unsigned short);
    indexBuffer = createBuffer(renderContext, indices, indicesSize);
    indexBufferView = plume::RenderIndexBufferView{ { indexBuffer.get() }, indicesSize, plume::RenderFormat::R16_UINT };

    shaderResource = description.shaderResource;
    
    plume::RenderGraphicsPipelineDesc pipelineDesc{};
    pipelineDesc.inputSlots = shaderResource->inputSlots.data();
    pipelineDesc.inputSlotsCount = shaderResource->inputSlots.size();
    pipelineDesc.inputElements = vertexLayout.data();
    pipelineDesc.inputElementsCount = vertexLayout.size();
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
