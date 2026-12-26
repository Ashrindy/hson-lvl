#include "graphics.h"
#include "../window.h"
#include "pipeline.h"
#include <plume_vulkan.h>
#include <cpuid.h>

Graphics* Graphics::instance = nullptr;

namespace plume {
    extern std::unique_ptr<RenderInterface> CreateVulkanInterface();
}

void RenderContext::init() {
    renderInterface = plume::CreateVulkanInterface();
    device = renderInterface->createDevice();
    commandQueue = device->createCommandQueue(plume::RenderCommandListType::DIRECT);
    copyCommandQueue = device->createCommandQueue(plume::RenderCommandListType::COPY);
    computeCommandQueue = device->createCommandQueue(plume::RenderCommandListType::COMPUTE);
}

void Graphics::createFramebuffers() {
    if (swapChain->getWidth() == 0 || swapChain->getHeight() == 0) return;

    framebuffers.clear();
    
    depthTextureViews.clear();
    depthTextures.clear();

    unsigned int textureCount{ swapChain->getTextureCount() };
    depthTextureViews.resize(textureCount);
    depthTextures.resize(textureCount);

    for (unsigned int i = 0; i < textureCount; i++) {
        const plume::RenderTexture* colorAttachment = swapChain->getTexture(i);

        plume::RenderTextureDesc dtexDesc{};
        dtexDesc.dimension = plume::RenderTextureDimension::TEXTURE_2D;
        dtexDesc.width = swapChain->getWidth();
        dtexDesc.height = swapChain->getHeight();
        dtexDesc.arraySize = 1;
        dtexDesc.depth = 1;
        dtexDesc.mipLevels = 1;
        dtexDesc.format = plume::RenderFormat::D32_FLOAT;
        dtexDesc.flags = plume::RenderTextureFlag::DEPTH_TARGET;
        depthTextures[i] = renderContext.device->createTexture(dtexDesc);

        plume::RenderTextureViewDesc dtexViewDesc{ plume::RenderTextureViewDesc::Texture2D(plume::RenderFormat::D32_FLOAT) };
        dtexViewDesc.mipLevels = 1;
        depthTextureViews[i] = depthTextures[i]->createTextureView(dtexViewDesc);

        // I am not even sure if this is needed, but it does get rid of an error I think..?
        {
            std::unique_ptr<plume::RenderCommandList> cmdList = renderContext.commandQueue->createCommandList();
            cmdList->begin();
            cmdList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderTextureBarrier{ depthTextures[i].get(), plume::RenderTextureLayout::DEPTH_WRITE });
            cmdList->end();

            std::unique_ptr<plume::RenderCommandFence> fence = renderContext.device->createCommandFence();

            renderContext.commandQueue->executeCommandLists(cmdList.get(), fence.get());
            renderContext.commandQueue->waitForCommandFence(fence.get());
        }

        plume::RenderFramebufferDesc fbDesc;
        fbDesc.colorAttachments = &colorAttachment;
        fbDesc.colorAttachmentsCount = 1;
        fbDesc.depthAttachment = depthTextures[i].get();

        auto framebuffer = renderContext.device->createFramebuffer(fbDesc);
        framebuffers.push_back(std::move(framebuffer));
    }
}

void Graphics::init() {
    renderContext.init();
    gpuName = renderContext.device->getDescription().name;

    unsigned int cpuInfo[4]{};
    __get_cpuid(0x80000000, &cpuInfo[0], &cpuInfo[1], &cpuInfo[2], &cpuInfo[3]);
    if (cpuInfo[0] >= 0x80000004) {
        cpuName.resize(50);
        for (int i = 0; i < 3; i++) {
            __get_cpuid(0x80000002 + i, &cpuInfo[0], &cpuInfo[1], &cpuInfo[2], &cpuInfo[3]);
            memcpy(cpuName.data() + i * 16, cpuInfo, 16);
        }
    }

    renderWindow = AppWindow::instance->getNativeWindow();

    swapChain = renderContext.commandQueue->createSwapChain({ renderWindow, plume::RenderFormat::B8G8R8A8_UNORM, FRAMES_IN_FLIGHT });
    swapChain->setVsyncEnabled(false);
    swapChain->resize();

    createFramebuffers();

    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) fences[i] = renderContext.device->createCommandFence(true);
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) computeFences[i] = renderContext.device->createCommandFence(true);
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) acquireSemaphores[i] = renderContext.device->createCommandSemaphore();
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) computeSemaphores[i] = renderContext.device->createCommandSemaphore();
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) releaseSemaphores[i] = renderContext.device->createCommandSemaphore();

    instance = this;
}

void Graphics::render() {
    static unsigned int imageIndex{ 0 };

    auto* fence = fences[renderContext.currentFrame].get();
    auto* computeFence = computeFences[renderContext.currentFrame].get();

    renderContext.computeCommandQueue->waitForCommandFence(computeFence);
    renderContext.commandQueue->waitForCommandFence(fence);

    if (swapChain->needsResize()) resize();

    for (auto& x : pipelineWorkers) x.queryPools(renderContext);

    auto* acquireSemaphore = acquireSemaphores[renderContext.currentFrame].get();
    auto* computeSemaphore = computeSemaphores[renderContext.currentFrame].get();

    swapChain->acquireTexture(acquireSemaphore, &imageIndex);
    renderContext.swapChainTexture = swapChain->getTexture(imageIndex);
    renderContext.swapChainFrameBuffer = framebuffers[imageIndex].get();

    auto* releaseSemaphore = releaseSemaphores[imageIndex].get();

    for (auto& x : pipelineWorkers) x.execute(renderContext);
    //for (auto& x : pipelineWorkers) x.hold();

    plume::RenderCommandSemaphore* waitSemaphores[] = {
        acquireSemaphore,
        computeSemaphore
    };
    auto* signalSemaphore = releaseSemaphore;

    auto& commandList = commandLists[renderContext.currentFrame];
    auto& computeCommandList = computeCommandLists[renderContext.currentFrame];

    renderContext.computeCommandQueue->executeCommandLists((const plume::RenderCommandList**)computeCommandList.data(), (unsigned int)computeCommandList.size(), nullptr, 0, &computeSemaphore, 1, computeFence);
    renderContext.commandQueue->executeCommandLists((const plume::RenderCommandList**)commandList.data(), (unsigned int)commandList.size(), waitSemaphores, 2u, &signalSemaphore, 1u, fence);

    swapChain->present(imageIndex, &signalSemaphore, 1);

    renderContext.currentFrame = (renderContext.currentFrame + 1) % FRAMES_IN_FLIGHT;
}

void Graphics::shutdown() {
    if (auto* vkDevice = dynamic_cast<plume::VulkanDevice*>(renderContext.device.get()))
        vkDeviceWaitIdle(vkDevice->vk);

    for (auto* pipeline : pipelines) {
        pipeline->shutdown();
        for (int i = 0; i < FRAMES_IN_FLIGHT; i++)
            pipeline->commandLists[i].reset();
        for (int i = 0; i < FRAMES_IN_FLIGHT; i++)
            pipeline->computeCommandLists[i].reset();
        delete pipeline;
    }

    for (const auto& [name, mdl] : models)
        delete mdl;

    for (auto* mesh : meshResources) {
        mesh->shutdown();
        delete mesh;
    }

    for (const auto& [name, shader] : shaderResources) {
        shader->shutdown();
        delete shader;
    }

    for (const auto& [name, texture] : textureResources) {
        if (!texture) continue;
        texture->shutdown();
        delete texture;
    }

    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) fences[i].reset();
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) computeFences[i].reset();
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) acquireSemaphores[i].reset();
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) computeSemaphores[i].reset();
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) releaseSemaphores[i].reset();

    framebuffers.clear();

    depthTextureViews.clear();
    depthTextures.clear();

    swapChain.reset();

    renderContext.copyCommandQueue.reset();
    renderContext.commandQueue.reset();
    renderContext.computeCommandQueue.reset();
    renderContext.device.reset();
    renderContext.renderInterface.reset();
}

void Graphics::resize() {
    if (auto* vkDevice = dynamic_cast<plume::VulkanDevice*>(renderContext.device.get()))
        vkDeviceWaitIdle(vkDevice->vk);

    swapChain->resize();
    renderContext.width = swapChain->getWidth();
    renderContext.height = swapChain->getHeight();
    createFramebuffers();
}

void Graphics::addPipeline(Pipeline* pipeline) {
    pipelines.push_back(pipeline);
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) {
        pipeline->commandLists[i] = renderContext.commandQueue->createCommandList();
        commandLists[i].push_back(pipeline->commandLists[i].get());
        pipeline->computeCommandLists[i] = renderContext.computeCommandQueue->createCommandList();
        computeCommandLists[i].push_back(pipeline->computeCommandLists[i].get());
        pipeline->queryPools[i] = renderContext.device->createQueryPool(4);
    }
    pipeline->init(renderContext);

    auto& worker = pipelineWorkers.emplace_back();
    worker.init(pipeline);
}

void Graphics::addListener(GraphicsListener* listener) {
    listeners.push_back(listener);
}

void Graphics::removeListener(GraphicsListener* listener) {
    listeners.erase(std::find(listeners.begin(), listeners.end(), listener));
}

MeshResource* Graphics::registerMeshResource(const MeshDescription& description) {
    MeshResource* mesh = new MeshResource{};
    mesh->init(description, renderContext);
    meshResources.push_back(mesh);
    for (auto* listener : listeners)
        listener->meshResourceAdded(mesh);
    return mesh;
}

ShaderResource* Graphics::registerShaderResource(const char* name, const ShaderDescription& description) {
    ShaderResource* shader = new ShaderResource{};
    shader->init(description, renderContext);
    shaderResources[name] = shader;
    for (auto* listener : listeners)
        listener->shaderResourceAdded(name, shader);
    return shader;
}

TextureResource* Graphics::registerTextureResource(const char* name, const TextureDescription& description) {
    TextureResource* texture = new TextureResource{};
    texture->init(description, renderContext);
    textureResources[name] = texture;
    return texture;
}

Model* Graphics::registerModel(const char* name, const ModelDescription& description) {
    Model* model = new Model{};
    model->init(description, renderContext);
    registerModel(name, model);
    return model;
}

void Graphics::registerModel(const char* name, Model* model) {
    models[name] = model;
    for (auto* meshResource : model->meshResources) {
        if (meshResource->transparent) {
            transparentModels.push_back(model);
            break;
        }
    }
    for (auto* listener : listeners)
        listener->modelResourceAdded(model);
}
