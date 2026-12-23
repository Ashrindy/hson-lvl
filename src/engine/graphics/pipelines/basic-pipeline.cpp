#include "basic-pipeline.h"
#include <plume_vulkan.h>

void BasicPipeline::init(RenderContext& context) {
    plume::RenderBufferDesc cBufferDesc{};
    cBufferDesc.size = sizeof(MainCBuffer);
    cBufferDesc.flags = plume::RenderBufferFlag::CONSTANT;
    cBufferDesc.heapType = plume::RenderHeapType::GPU_UPLOAD;
    mainCBuffer = context.device->createBuffer(cBufferDesc);
    mappedGpuMemory = (MainCBuffer*)mainCBuffer->map();

    resize(1280, 720, context);

    Graphics::instance->addListener(this);
}

void BasicPipeline::render(RenderContext& context) {
    commandList->clearColor(0, { 0.1f, 0.12f, 0.15f, 1.0f });
    commandList->clearDepth();

    commandList->setViewports({ 0, 0, (float)width, (float)height });
    commandList->setScissors({ 0, 0, (int)width, (int)height });

    auto* graphics = Graphics::instance;

    if (graphics->models.size() == 0) return;

    if (prevPipelineInfo != pipelineInfo) {
        new (mappedGpuMemory) MainCBuffer{
            .viewMat = pipelineInfo.viewportData.viewMat,
            .projMat = pipelineInfo.viewportData.projMat
        };
    }

    for (const auto& [name, model] : graphics->models) {
        if (model->meshResources.size() == 0 || model->instances.size() == 0 || !model->visible) continue;

        for (auto* meshResource : model->meshResources[0]) {
            if (meshResource->transparent) continue;

            commandList->setGraphicsPipelineLayout(meshResource->shaderResource->pipelineLayout.get());
            commandList->setPipeline(meshResource->pipeline.get());

            if (model->isInstanced()) {
                plume::RenderVertexBufferView views[2] {
                    meshResource->vertexBufferView,
                    model->instanceDataBufferView
                };
                commandList->setVertexBuffers(0, views, 2, meshResource->inputSlots.data());
            }
            else {
                commandList->setVertexBuffers(0, &meshResource->vertexBufferView, 1, meshResource->inputSlots.data());

                commandList->setGraphicsPushConstants(0, &model->instances.begin()->second);
            }

            commandList->setIndexBuffer(&meshResource->indexBufferView);

            commandList->setGraphicsDescriptorSet(meshResource->descriptors[0].get(), 0);

            commandList->drawIndexedInstanced(meshResource->indexCount, model->instances.size(), 0, 0, 0);
        }
    }

    for (const auto* model : graphics->transparentModels) {
        if (model->meshResources.size() == 0 || model->instances.size() == 0 || !model->visible) continue;

        for (auto* meshResource : model->meshResources[0]) {
            if (!meshResource->transparent) continue;

            commandList->setGraphicsPipelineLayout(meshResource->shaderResource->pipelineLayout.get());
            commandList->setPipeline(meshResource->pipeline.get());

            if (model->isInstanced()) {
                plume::RenderVertexBufferView views[2] {
                    meshResource->vertexBufferView,
                    model->instanceDataBufferView
                };
                commandList->setVertexBuffers(0, views, 2, meshResource->inputSlots.data());
            }
            else {
                commandList->setVertexBuffers(0, &meshResource->vertexBufferView, 1, meshResource->inputSlots.data());

                commandList->setGraphicsPushConstants(0, &model->instances.begin()->second);
            }

            commandList->setIndexBuffer(&meshResource->indexBufferView);

            commandList->setGraphicsDescriptorSet(meshResource->descriptors[0].get(), 0);

            commandList->drawIndexedInstanced(meshResource->indexCount, model->instances.size(), 0, 0, 0);
        }
    }

    prevPipelineInfo = pipelineInfo;
}

void BasicPipeline::execute(RenderContext& context) {
    if (pipelineInfo.camera)
        pipelineInfo.viewportData = pipelineInfo.camera->getViewportData();

    commandList->begin();
    commandList->resetQueryPool(queryPool, 2, 2);
    commandList->writeTimestamp(queryPool, 2);

    computeCommandList->begin();
    computeCommandList->resetQueryPool(queryPool, 0, 2);
    computeCommandList->writeTimestamp(queryPool, 0);

    commandList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderTextureBarrier{ screenTex.get(), plume::RenderTextureLayout::COLOR_WRITE });

    commandList->setFramebuffer(screenFb.get());

    render(context);

    commandList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderTextureBarrier{ screenTex.get(), plume::RenderTextureLayout::SHADER_READ });

    computeCommandList->writeTimestamp(queryPool, 1);
    computeCommandList->end();

    commandList->writeTimestamp(queryPool, 3);
    commandList->end();
}

void BasicPipeline::shutdown() {
    mainCBuffer->unmap();
    mainCBuffer.reset();
    delete pipelineInfo.camera;
    Graphics::instance->removeListener(this);
    screenDs.reset();
    screenFb.reset();
    screenDTexView.reset();
    screenDTex.reset();
    screenTex.reset();
}

void BasicPipeline::meshResourceAdded(MeshResource* meshResource) {
    meshResource->descriptors[0]->setBuffer(0, mainCBuffer.get());
}

void BasicPipeline::resize(unsigned int width, unsigned int height, RenderContext& context) {
    if (auto* vkDevice = dynamic_cast<plume::VulkanDevice*>(context.device.get()))
        vkDeviceWaitIdle(vkDevice->vk);

    if (pipelineInfo.camera)
        pipelineInfo.camera->setAspectRatio((float)width / (float)height);

    screenDs.reset();
    screenFb.reset();
    screenDTexView.reset();
    screenDTex.reset();
    screenTex.reset();

    this->width = width;
    this->height = height;

    plume::RenderTextureDesc texDesc{};
    texDesc.dimension = plume::RenderTextureDimension::TEXTURE_2D;
    texDesc.width = width;
    texDesc.height = height;
    texDesc.arraySize = 1;
    texDesc.depth = 1;
    texDesc.mipLevels = 1;
    texDesc.format = plume::RenderFormat::B8G8R8A8_UNORM;
    texDesc.flags = plume::RenderTextureFlag::RENDER_TARGET;
    screenTex = context.device->createTexture(texDesc);

    plume::RenderTextureDesc dtexDesc{};
    dtexDesc.dimension = plume::RenderTextureDimension::TEXTURE_2D;
    dtexDesc.width = width;
    dtexDesc.height = height;
    dtexDesc.arraySize = 1;
    dtexDesc.depth = 1;
    dtexDesc.mipLevels = 1;
    dtexDesc.format = plume::RenderFormat::D32_FLOAT_S8_UINT;
    dtexDesc.flags = plume::RenderTextureFlag::DEPTH_TARGET;
    screenDTex = context.device->createTexture(dtexDesc);

    plume::RenderTextureViewDesc dtexViewDesc{ plume::RenderTextureViewDesc::Texture2D(plume::RenderFormat::D32_FLOAT_S8_UINT) };
    dtexViewDesc.mipLevels = 1;
    screenDTexView = screenDTex->createTextureView(dtexViewDesc);

    plume::RenderFramebufferDesc fbDesc{};
    const plume::RenderTexture* attachments = screenTex.get();
    fbDesc.colorAttachments = &attachments;
    fbDesc.colorAttachmentsCount = 1;
    fbDesc.depthAttachment = screenDTex.get();
    fbDesc.depthAttachmentView = screenDTexView.get();
    screenFb = context.device->createFramebuffer(fbDesc);

    if (!screenDs) {
        plume::RenderDescriptorRange dr{};
        dr.type = plume::RenderDescriptorRangeType::TEXTURE;
        dr.count = 1;

        plume::RenderDescriptorSetDesc dcDesc{};
        dcDesc.descriptorRanges = &dr;
        dcDesc.descriptorRangesCount = 1;
        screenDs = context.device->createDescriptorSet(dcDesc);
    }

    screenDs->setTexture(0, screenTex.get(), plume::RenderTextureLayout::SHADER_READ);
}
