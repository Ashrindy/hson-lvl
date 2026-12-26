#include "basic-pipeline.h"
#include <plume_vulkan.h>
#include <instance_optimization.h>

void ModelDrawInfo::initDescriptorSet(RenderContext& context) {
    size_t meshCount{ model->meshResources.size() };
    
    plume::RenderBufferDesc bufferDesc{};
    bufferDesc.size = sizeof(MeshInfo) * meshCount;
    bufferDesc.flags = plume::RenderBufferFlag::STORAGE | plume::RenderBufferFlag::DEVICE_ADDRESSABLE;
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

    modelInfo.instanceCount = model->instances.size();
    modelInfo.lodCount = model->lodCount;
    modelInfo.meshCount = meshCount;
    modelInfo.isInstanced = model->isInstanced();
    if (model->instanceDataBuffer)
        modelInfo.instances = model->instanceDataBuffer->getDeviceAddress();
    modelInfo.meshInfos = meshInfoBuffer->getDeviceAddress();
    modelInfo.lodInfos = indexCountsBuffer->getDeviceAddress();
}

void ModelDrawInfo::rebuild(RenderContext& context) {
    modelInfo.instanceCount = model->instances.size();
    modelInfo.instances = model->instanceDataBuffer->getDeviceAddress();

    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++)
        if (drawCommandBuffers[x])
            drawCommandBuffers[x]->unmap();
    
    plume::RenderBufferDesc bufferDesc{};
    bufferDesc.size = model->meshResources.size() * model->instances.size() * 20;
    bufferDesc.flags = plume::RenderBufferFlag::STORAGE | plume::RenderBufferFlag::INDIRECT | plume::RenderBufferFlag::DEVICE_ADDRESSABLE;
    bufferDesc.heapType = plume::RenderHeapType::UPLOAD;
    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) {
        drawCommandBuffers[x] = context.device->createBuffer(bufferDesc);
        drawCommandBuffers[x]->map();
    }
}

void ModelDrawInfo::shutdown() {
    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) {
        if (!drawCommandBuffers[x]) continue;
        drawCommandBuffers[x]->unmap();
        drawCommandBuffers[x].reset();
    }
    meshInfoBuffer.reset();
}

void BasicPipeline::addModelDrawInfo(Model* model) {
    auto& renderContext = Graphics::instance->renderContext;
    /*if (auto* vkDevice = dynamic_cast<plume::VulkanDevice*>(renderContext.device.get()))
        vkDeviceWaitIdle(vkDevice->vk);*/

    auto& modelDrawInfo = modelDrawInfos.emplace_back(model, renderContext);
    biggestMeshCount = std::max(modelDrawInfo.model->meshResources.size(), biggestMeshCount);
    biggestInstanceCount = std::max(modelDrawInfo.model->instances.size(), biggestInstanceCount);

    plume::RenderBufferDesc bufferDesc{};
    size_t modelDrawInfoCount = modelDrawInfos.size();
    bufferDesc.size = sizeof(ModelInfo) * modelDrawInfoCount;
    bufferDesc.flags = plume::RenderBufferFlag::STORAGE;
    bufferDesc.heapType = plume::RenderHeapType::UPLOAD;
    if (modelInfoBuffer) modelInfoBuffer->unmap();
    modelInfoBuffer = renderContext.device->createBuffer(bufferDesc);
    modelInfoData = (ModelInfo*)modelInfoBuffer->map();
    for (auto y = 0; y < modelDrawInfoCount; y++)
        modelInfoData[y] = modelDrawInfos[y].modelInfo;

    bufferDesc.size = sizeof(int64_t) * modelDrawInfoCount;
    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) {
        drawCommandBuffers[x] = renderContext.device->createBuffer(bufferDesc);

        auto* drawCommandBufferData = (uint64_t*)drawCommandBuffers[x]->map();
        for (auto y = 0; y < modelDrawInfoCount; y++)
            if (modelDrawInfos[y].drawCommandBuffers[x])
                drawCommandBufferData[y] = modelDrawInfos[y].drawCommandBuffers[x]->getDeviceAddress();
            else
                drawCommandBufferData[y] = 0;
        drawCommandBuffers[x]->unmap();

        descriptorSets[x]->setBuffer(1, modelInfoBuffer.get());
        descriptorSets[x]->setBuffer(2, drawCommandBuffers[x].get());
    }
}

void BasicPipeline::init(RenderContext& context) {
    plume::RenderBufferDesc cBufferDesc{};
    cBufferDesc.size = sizeof(MainCBuffer);
    cBufferDesc.flags = plume::RenderBufferFlag::CONSTANT;
    cBufferDesc.heapType = plume::RenderHeapType::GPU_UPLOAD;
    mainCBuffer = context.device->createBuffer(cBufferDesc);
    mappedGpuMemory = (MainCBuffer*)mainCBuffer->map();

    static const std::vector<plume::RenderDescriptorRange> ranges {
        { plume::RenderDescriptorRangeType::CONSTANT_BUFFER,   0, 1 },
        { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 1, 1 },
        { plume::RenderDescriptorRangeType::STRUCTURED_BUFFER, 2, 1 }
    };

    auto* computeShaderResource = Graphics::instance->registerShaderResource("instance_optimization", {
        .computeShaderData = instance_optimization_shader,
        .computeShaderSize = sizeof(instance_optimization_shader),
        .descriptorSetDescs = { ranges }
    });
    computeShader.init({
        .shaderResource = computeShaderResource
    }, context);

    cBufferDesc.size = sizeof(CameraInfo);
    cameraInfoBuffer = context.device->createBuffer(cBufferDesc);
    cameraInfoData = (CameraInfo*)cameraInfoBuffer->map();

    for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) {
        descriptorSets[x] = context.device->createDescriptorSet({ ranges.data(), (unsigned int)ranges.size() });
        descriptorSets[x]->setBuffer(0, cameraInfoBuffer.get());
    }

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
        cameraInfoData->cameraPosition = pipelineInfo.camera->position;
        cameraInfoData->frustum = pipelineInfo.camera->frustum;
    }

    size_t curModelDrawInfo{ 0 };
    for (auto& modelDrawInfo : modelDrawInfos) {
        if (modelDrawInfo.model->isInstanced())
            if (modelDrawInfo.model->instanceBufferDirty) {
                //for (auto x = 0; x < FRAMES_IN_FLIGHT; x++)
                    //context.computeCommandQueue->waitForCommandFence(Graphics::instance->computeFences[x].get());
                modelDrawInfo.rebuild(context);
                modelInfoData[curModelDrawInfo] = modelDrawInfo.modelInfo;
                for (auto x = 0; x < FRAMES_IN_FLIGHT; x++) {
                    auto& drawCmdBuffer = drawCommandBuffers[x];
                    auto* drawCmds = (uint64_t*)drawCmdBuffer->map();
                    if (modelDrawInfo.drawCommandBuffers[x])
                        drawCmds[curModelDrawInfo] = modelDrawInfo.drawCommandBuffers[x]->getDeviceAddress();
                    else
                        drawCmds[curModelDrawInfo] = 0;
                    drawCmdBuffer->unmap();
                }
                modelDrawInfo.model->instanceBufferDirty = false;
            }
        curModelDrawInfo++;
    }

    computeCommandList->setComputePipelineLayout(computeShader.shaderResource->pipelineLayout.get());
    computeCommandList->setPipeline(computeShader.pipeline.get());
    computeCommandList->setComputeDescriptorSet(descriptorSets[context.currentFrame].get(), 0);
    computeCommandList->dispatch((modelDrawInfos.size() + 7) / 8, (biggestMeshCount + 7) / 8, (biggestInstanceCount + 15) / 16);

    for (auto& modelDrawInfo : modelDrawInfos) {
        auto* model = modelDrawInfo.model;
        if (model->meshResources.size() == 0 || model->instances.size() == 0 || !model->visible) continue;
        size_t instanceCount{ model->instanceBuffer.size() };

        plume::RenderVertexBufferView views[2] {
            {},
            model->instanceDataBufferView
        };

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
    addModelDrawInfo(modelResource);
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
