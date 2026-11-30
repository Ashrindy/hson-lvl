#include "basic-pipeline.h"

struct MainCBuffer {
    glm::mat4x4 viewMat;
    glm::mat4x4 projMat;
};

void BasicPipeline::init(RenderContext& context) {
    plume::RenderBufferDesc cBufferDesc{};
    cBufferDesc.size = sizeof(MainCBuffer);
    cBufferDesc.flags = plume::RenderBufferFlag::CONSTANT;
    cBufferDesc.heapType = plume::RenderHeapType::UPLOAD;
    mainCBuffer = context.device->createBuffer(cBufferDesc);

    /*plume::RenderTextureDesc texDesc{};
    texDesc.dimension = plume::RenderTextureDimension::TEXTURE_2D;
    texDesc.width = 1280;
    texDesc.height = 720;
    texDesc.arraySize = 1;
    texDesc.depth = 1;
    texDesc.mipLevels = 1;
    texDesc.format = plume::RenderFormat::B8G8R8A8_UNORM;
    texDesc.flags = plume::RenderTextureFlag::RENDER_TARGET;
    screenTex = context.device->createTexture(texDesc);

    plume::RenderTextureDesc dtexDesc{};
    dtexDesc.dimension = plume::RenderTextureDimension::TEXTURE_2D;
    dtexDesc.width = 1280;
    dtexDesc.height = 720;
    dtexDesc.arraySize = 1;
    dtexDesc.depth = 1;
    dtexDesc.mipLevels = 1;
    dtexDesc.format = plume::RenderFormat::D32_FLOAT;
    dtexDesc.flags = plume::RenderTextureFlag::DEPTH_TARGET;
    screenDTex = context.device->createTexture(dtexDesc);

    plume::RenderTextureViewDesc dtexViewDesc{ plume::RenderTextureViewDesc::Texture2D(plume::RenderFormat::D32_FLOAT) };
    dtexViewDesc.mipLevels = 1;
    screenDTexView = screenDTex->createTextureView(dtexViewDesc);

    plume::RenderFramebufferDesc fbDesc{};
    const plume::RenderTexture* attachments = screenTex.get();
    fbDesc.colorAttachments = &attachments;
    fbDesc.colorAttachmentsCount = 1;
    fbDesc.depthAttachment = screenDTex.get();
    fbDesc.depthAttachmentView = screenDTexView.get();
    screenFb = context.device->createFramebuffer(fbDesc);

    plume::RenderDescriptorRange dr{};
    dr.type = plume::RenderDescriptorRangeType::TEXTURE;
    dr.count = 1;

    plume::RenderDescriptorSetDesc dcDesc{};
    dcDesc.descriptorRanges = &dr;
    dcDesc.descriptorRangesCount = 1;
    screenDs = context.device->createDescriptorSet(dcDesc);

    screenDs->setTexture(0, screenTex.get(), plume::RenderTextureLayout::COLOR_WRITE);*/

    pipelineInfo.camera = new Camera{};
    pipelineInfo.camera->setPosition({ 1, 1, -10 });

    Graphics::instance->addListener(this);
}

void BasicPipeline::render(RenderContext& context) {
    commandList->clearColor(0, { 0.1f, 0.12f, 0.15f, 1.0f });
    commandList->clearDepth();
    commandList->clearDepthStencil();

    plume::RenderViewport viewport{};
    viewport.width = context.width;
    viewport.height = context.height;
    commandList->setViewports(viewport);

    auto* graphics = Graphics::instance;

    if (graphics->models.size() == 0) return;

    MainCBuffer cbuffer{
        .viewMat = pipelineInfo.viewportData.viewMat,
        .projMat = pipelineInfo.viewportData.projMat
    };
    void* mappedData = mainCBuffer->map();
    memcpy(mappedData, &cbuffer, sizeof(MainCBuffer));
    mainCBuffer->unmap();

    for (auto* model : graphics->models) {
        if (model->meshResources.size() == 0 || model->instances.size() == 0) continue;

        for (auto* meshResource : model->meshResources) {
            commandList->setGraphicsPipelineLayout(meshResource->shaderResource->pipelineLayout.get());
            commandList->setPipeline(meshResource->pipeline.get());

            if (model->instances.size() > 1) {
                plume::RenderVertexBufferView views[2] {
                    meshResource->vertexBufferView,
                    model->instanceDataBufferView
                };
                commandList->setVertexBuffers(0, views, 2, meshResource->inputSlots.data());
            }
            else {
                commandList->setVertexBuffers(0, &meshResource->vertexBufferView, 1, meshResource->inputSlots.data());

                commandList->setGraphicsPushConstants(0, &model->instances[0]);
            }

            commandList->setIndexBuffer(&meshResource->indexBufferView);

            commandList->setGraphicsDescriptorSet(meshResource->shaderResource->descriptors[0].get(), 0);

            commandList->drawIndexedInstanced(meshResource->indexCount, model->instances.size(), 0, 0, 0);
        }
    }
}

/*void BasicPipeline::execute(RenderContext& context) {
    commandList->begin();
    commandList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderTextureBarrier{ screenDTex.get(), plume::RenderTextureLayout::COLOR_WRITE });

    commandList->setFramebuffer(screenFb.get());

    render(context);

    commandList->barriers(plume::RenderBarrierStage::NONE, plume::RenderTextureBarrier{ screenDTex.get(), plume::RenderTextureLayout::PRESENT });

    commandList->end();
}*/

void BasicPipeline::shutdown() {
    mainCBuffer.reset();
    delete pipelineInfo.camera;
    Graphics::instance->removeListener(this);
}

void BasicPipeline::shaderResourceAdded(const char* name, ShaderResource* shaderResource) {
    shaderResource->descriptors[0]->setBuffer(0, mainCBuffer.get());
}
