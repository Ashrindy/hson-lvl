#include "basic-pipeline.h"
#include <plume_vulkan.h>
#include <instance_optimization.h>

void ModelDrawInfo::initDescriptorSet(RenderContext& context) {
    size_t meshCount{ model->meshResources.size() };
    plume::RenderBufferDesc bufferDesc{};
    bufferDesc.size = sizeof(MeshInfo) * meshCount;
    bufferDesc.flags = plume::RenderBufferFlag::STORAGE;
    bufferDesc.heapType = plume::RenderHeapType::UPLOAD;
    meshInfoBuffer = context.device->createBuffer(bufferDesc);
    bufferDesc.size = sizeof(LODInfo) * model->lodCount * meshCount;
    indexCountsBuffer = context.device->createBuffer(bufferDesc);
    auto* indexCountsData = (LODInfo*)indexCountsBuffer->map();
    auto* meshInfoData = (MeshInfo*)meshInfoBuffer->map();
    for (auto x = 0; x < meshCount; x++) {
        auto* mesh = model->meshResources[x];
        uint32_t currentIndexOffset{ 0 };
        for (auto y = 0; y < model->lodCount; y++) {
            auto& lodInfo = indexCountsData[x * model->lodCount + y];
            lodInfo.indexCount = mesh->lodSets[y].indexCount;
            lodInfo.indexOffset = currentIndexOffset;
            currentIndexOffset += lodInfo.indexCount;
        }
        meshInfoData[x].aabbMin = mesh->aabb.min;
        meshInfoData[x].aabbMax = mesh->aabb.max;
    }
    meshInfoBuffer->unmap();
    indexCountsBuffer->unmap();

    static plume::RenderDescriptorRange ranges[] {
        { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 0, 1 },
        { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 1, 1 },
        { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 2, 1 },
        { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 3, 1 }
    };
    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) {
        descriptorSets[x] = context.device->createDescriptorSet({ ranges, 4 });
        descriptorSets[x]->setBuffer(1, meshInfoBuffer.get());
        descriptorSets[x]->setBuffer(2, indexCountsBuffer.get());
    }
}

void ModelDrawInfo::rebuild(RenderContext& context) {
    plume::RenderBufferDesc bufferDesc{};
    bufferDesc.size = model->meshResources.size() * model->instances.size() * 20;
    bufferDesc.flags = plume::RenderBufferFlag::STORAGE | plume::RenderBufferFlag::INDIRECT;
    bufferDesc.heapType = plume::RenderHeapType::DEFAULT;
    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) {
        drawCommandBuffers[x] = context.device->createBuffer(bufferDesc);
        descriptorSets[x]->setBuffer(0, model->instanceDataBuffer.get());
        descriptorSets[x]->setBuffer(3, drawCommandBuffers[x].get());
    }
}

void ModelDrawInfo::shutdown() {
    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) {
        descriptorSets[x].reset();
        drawCommandBuffers[x].reset();
    }
    meshInfoBuffer.reset();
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
                { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 1, 1 },
                { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 2, 1 },
                { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 3, 1 }
            }
        },
        .pushConstantDescs = {
            { 0, 0, 0, sizeof(InstanceOptimizationInfo), plume::RenderShaderStageFlag::COMPUTE }
        }
    });
    computeShader.init({
        .shaderResource = computeShaderResource
    }, context);

    resize(1280, 720, context);

    Graphics::instance->addListener(this);
}

void BasicPipeline::render(RenderContext& context) {
    commandList->clearColor(0, { 0.0f, 0.0f, 0.0f, 1.0f });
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
        instanceOptimizationInfo.cameraPosition = pipelineInfo.camera->position;
        instanceOptimizationInfo.frustum = pipelineInfo.camera->frustum;
    }

    computeCommandList->setComputePipelineLayout(computeShader.shaderResource->pipelineLayout.get());
    computeCommandList->setPipeline(computeShader.pipeline.get());

    for (auto& modelDrawInfo : modelDrawInfos) {
        auto* model = modelDrawInfo.model;
        if (model->meshResources.size() == 0 || model->instances.size() == 0 || !model->visible) continue;
        size_t meshCount{ model->meshResources.size() };
        size_t instanceCount{ model->instanceBuffer.size() };

        plume::RenderVertexBufferView views[2] {
            {},
            model->instanceDataBufferView
        };

        if (model->isInstanced()) {
            if (model->instanceBufferDirty) {
                modelDrawInfo.rebuild(context);
                model->instanceBufferDirty = false;
            }

            instanceOptimizationInfo.lodCount = model->lodCount;
            instanceOptimizationInfo.instanceCount = instanceCount;
            instanceOptimizationInfo.meshCount = meshCount;

            computeCommandList->setComputePushConstants(0, &instanceOptimizationInfo);
            computeCommandList->setComputeDescriptorSet(modelDrawInfo.descriptorSets[context.currentFrame].get(), 0);
            computeCommandList->dispatch(meshCount, (instanceCount + 31) / 32, 1);
        }

        size_t currentMesh{ 0 };
        for (auto* meshResource : model->meshResources) {
            if (meshResource->transparent) {
                currentMesh++;
                continue;
            }

            // Unsure whether this *should* be here..? Removing it does nothing but improve performance, so I have no idea lol.
            /*if (model->isInstanced())
                commandList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderBufferBarrier{ modelDrawInfo.drawCommandBuffers[context.currentFrame].get(), plume::RenderBufferAccess::READ });*/
            
            commandList->setGraphicsPipelineLayout(meshResource->shaderResource->pipelineLayout.get());
            commandList->setPipeline(meshResource->pipeline.get());

            if (model->isInstanced()) {
                views[0] = meshResource->vertexBufferView;
                commandList->setVertexBuffers(0, views, 2, meshResource->inputSlots.data());
            }
            else {
                commandList->setVertexBuffers(0, &meshResource->vertexBufferView, 1, meshResource->inputSlots.data());

                commandList->setGraphicsPushConstants(0, &model->instances.begin()->second);
            }

            commandList->setIndexBuffer(&meshResource->indexBufferView);

            commandList->setGraphicsDescriptorSet(meshResource->descriptors[0].get(), 0);

            if (model->isInstanced())
                commandList->drawIndexedIndirect(modelDrawInfo.drawCommandBuffers[context.currentFrame].get(), instanceCount, instanceCount * currentMesh * 20);
            else
                commandList->drawIndexedInstanced(meshResource->lodSets[0].indexCount, 1, 0, 0, 0);

            currentMesh++;
        }
    }

    for (const auto* model : graphics->transparentModels) {
        if (model->meshResources.size() == 0 || model->instances.size() == 0 || !model->visible) continue;

        plume::RenderVertexBufferView views[2] {
            {},
            model->instanceDataBufferView
        };

        for (auto* meshResource : model->meshResources) {
            if (!meshResource->transparent) continue;

            commandList->setGraphicsPipelineLayout(meshResource->shaderResource->pipelineLayout.get());
            commandList->setPipeline(meshResource->pipeline.get());

            if (model->isInstanced()) {
                views[0] = meshResource->vertexBufferView;
                commandList->setVertexBuffers(0, views, 2, meshResource->inputSlots.data());
            }
            else {
                commandList->setVertexBuffers(0, &meshResource->vertexBufferView, 1, meshResource->inputSlots.data());

                commandList->setGraphicsPushConstants(0, &model->instances.begin()->second);
            }

            commandList->setIndexBuffer(&meshResource->indexBufferView);

            commandList->setGraphicsDescriptorSet(meshResource->descriptors[0].get(), 0);

            commandList->drawIndexedInstanced(meshResource->lodSets[0].indexCount, model->instances.size(), 0, 0, 0);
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
    for (auto& modelDrawInfo : modelDrawInfos)
        modelDrawInfo.shutdown();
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

void BasicPipeline::modelResourceAdded(Model* modelResource) {
    modelDrawInfos.emplace_back(modelResource, Graphics::instance->renderContext);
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
