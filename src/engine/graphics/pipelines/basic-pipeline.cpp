#include "basic-pipeline.h"
#include <instance_optimization.h>

void ModelDrawInfo::initDescriptorSet(RenderContext& context) {
    static plume::RenderDescriptorRange ranges[] {
        { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 0, 1 },
        { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 1, 1 }
    };
    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) 
        for (auto y = 0; y < model->meshResources[0].size(); y++)
            descriptorSets[x].emplace_back() = context.device->createDescriptorSet({ ranges, 2 });
}

void ModelDrawInfo::rebuild(RenderContext& context) {
    plume::RenderBufferDesc bufferDesc{};
    bufferDesc.size = model->instances.size() * 20;
    bufferDesc.flags = plume::RenderBufferFlag::STORAGE | plume::RenderBufferFlag::INDIRECT;
    bufferDesc.heapType = plume::RenderHeapType::DEFAULT;
    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) {
        drawCommandBuffers[x].clear();
        drawCommandBuffers[x].reserve(model->meshResources[0].size());
        for (auto y = 0; y < model->meshResources[0].size(); y++) {
            auto& drawCommandBuffer = drawCommandBuffers[x].emplace_back();
            drawCommandBuffer = context.device->createBuffer(bufferDesc);
            descriptorSets[x][y]->setBuffer(0, model->instanceDataBuffer.get());
            descriptorSets[x][y]->setBuffer(1, drawCommandBuffer.get());
        }
    }
}

void ModelDrawInfo::shutdown() {
    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) {
        descriptorSets[x].clear();
        drawCommandBuffers[x].clear();
    }
}

void BasicPipeline::init(RenderContext& context) {
    plume::RenderBufferDesc cBufferDesc{};
    cBufferDesc.size = sizeof(MainCBuffer);
    cBufferDesc.flags = plume::RenderBufferFlag::CONSTANT;
    cBufferDesc.heapType = plume::RenderHeapType::GPU_UPLOAD;
    mainCBuffer = context.device->createBuffer(cBufferDesc);
    mappedGpuMemory = (MainCBuffer*)mainCBuffer->map();
    auto* computeShaderResource = Graphics::instance->registerShaderResource("instance_optimization", {
        .computeShaderData = instance_optimization_shader,
        .computeShaderSize = sizeof(instance_optimization_shader),
        .descriptorSetDescs = {
            {
                { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 0, 1 },
                { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 1, 1 }
            }
        },
        .pushConstantDescs = {
            { 0, 0, 0, sizeof(InstanceOptimizationInfo), plume::RenderShaderStageFlag::COMPUTE }
        }
    });
    computeShader.init({
        .shaderResource = computeShaderResource
    }, context);

    //resize(1280, 720, context);

    Graphics::instance->addListener(this);
}

void BasicPipeline::render(RenderContext& context) {
    commandList->clearColor(0, { 0.1f, 0.12f, 0.15f, 1.0f });
    commandList->clearDepth();

    commandList->setViewports({ 0, 0, (float)context.width, (float)context.height });
    commandList->setScissors({ 0, 0, (int)context.width, (int)context.height });

    auto* graphics = Graphics::instance;

    if (graphics->models.size() == 0) return;

    if (prevPipelineInfo != pipelineInfo) {
        new (mappedGpuMemory) MainCBuffer{
            .viewMat = pipelineInfo.viewportData.viewMat,
            .projMat = pipelineInfo.viewportData.projMat
        };
        instanceOptimizationInfo.cameraPosition = pipelineInfo.camera->position;
        instanceOptimizationInfo.frustum = pipelineInfo.camera->frustum;
    }

    for (auto& modelDrawInfo : modelDrawInfos) {
        auto* model = modelDrawInfo.model;
        if (model->meshResources.size() == 0 || model->instances.size() == 0 || !model->visible) continue;

        if (model->isInstanced()) {
            if (model->instanceBufferDirty) {
                modelDrawInfo.rebuild(context);
                model->instanceBufferDirty = false;
            }

            instanceOptimizationInfo.lodCount = model->meshResources.size();
            instanceOptimizationInfo.instanceCount = model->instanceBuffer.size();

            computeCommandList->setComputePipelineLayout(computeShader.shaderResource->pipelineLayout.get());
            computeCommandList->setPipeline(computeShader.pipeline.get());
        }

        size_t currentMesh{ 0 };
        for (auto* meshResource : model->meshResources[0]) {
            if (meshResource->transparent) {
                currentMesh++;
                continue;
            }

            if (model->isInstanced()) {
                instanceOptimizationInfo.indexCount = meshResource->indexCount;
                instanceOptimizationInfo.aabbMin = meshResource->aabb.min;
                instanceOptimizationInfo.aabbMax = meshResource->aabb.max;

                computeCommandList->setComputePushConstants(0, &instanceOptimizationInfo);
                computeCommandList->setComputeDescriptorSet(modelDrawInfo.descriptorSets[context.currentFrame][currentMesh].get(), 0);
                computeCommandList->dispatch((model->instanceBuffer.size() + 63) / 64, 1, 1);
            }

            // Unsure whether this *should* be here..? Removing it does nothing but improve performance, so I have no idea lol.
            /*if (model->isInstanced())
                commandList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderBufferBarrier{ modelDrawInfo.drawCommandBuffers[context.currentFrame][currentMesh].get(), plume::RenderBufferAccess::READ });*/
            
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

            if (model->isInstanced())
                commandList->drawIndexedIndirect(modelDrawInfo.drawCommandBuffers[context.currentFrame][currentMesh].get(), model->instances.size());
            else
                commandList->drawIndexedInstanced(meshResource->indexCount, 1, 0, 0, 0);

            currentMesh++;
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

/*void BasicPipeline::execute(RenderContext& context) {
    if (pipelineInfo.camera)
        pipelineInfo.viewportData = pipelineInfo.camera->getViewportData();

    commandList->begin();
    commandList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderTextureBarrier{ screenTex.get(), plume::RenderTextureLayout::COLOR_WRITE });

    commandList->setFramebuffer(screenFb.get());

    render(context);

    commandList->end();
}*/

void BasicPipeline::shutdown() {
    for (auto& modelDrawInfo : modelDrawInfos)
        modelDrawInfo.shutdown();
    mainCBuffer->unmap();
    mainCBuffer.reset();
    delete pipelineInfo.camera;
    Graphics::instance->removeListener(this);
}

void BasicPipeline::meshResourceAdded(MeshResource* meshResource) {
    meshResource->descriptors[0]->setBuffer(0, mainCBuffer.get());
}

void BasicPipeline::modelResourceAdded(Model* modelResource) {
    modelDrawInfos.emplace_back(modelResource, Graphics::instance->renderContext);
}

/*void BasicPipeline::resize(unsigned int width, unsigned int height, RenderContext& context) {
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

    plume::RenderDescriptorRange dr{};
    dr.type = plume::RenderDescriptorRangeType::TEXTURE;
    dr.count = 1;

    plume::RenderDescriptorSetDesc dcDesc{};
    dcDesc.descriptorRanges = &dr;
    dcDesc.descriptorRangesCount = 1;
    screenDs = context.device->createDescriptorSet(dcDesc);

    screenDs->setTexture(0, screenTex.get(), plume::RenderTextureLayout::SHADER_READ);
}*/
