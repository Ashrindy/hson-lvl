#include "graphics.h"
#include "../window.h"
#include "pipeline.h"
#include <plume_vulkan.h>

Graphics* Graphics::instance = nullptr;

namespace plume {
#ifdef WIN32
    extern std::unique_ptr<RenderInterface> CreateVulkanInterface();
#else
    extern std::unique_ptr<RenderInterface> CreateVulkanInterface(RenderWindow sdlWindow);
#endif
}

void RenderContext::init() {
    renderInterface = plume::CreateVulkanInterface();
    device = renderInterface->createDevice();
    commandQueue = device->createCommandQueue(plume::RenderCommandListType::DIRECT);
}

void Graphics::createFramebuffers() {
    framebuffers.clear();

    depthTextureViews.clear();
    depthTextures.clear();
    depthTextureViews.resize(swapChain->getTextureCount());
    depthTextures.resize(swapChain->getTextureCount());

    for (unsigned int i = 0; i < swapChain->getTextureCount(); i++) {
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

    renderWindow = (plume::RenderWindow)Window::instance->getNativeWindow();

    swapChain = renderContext.commandQueue->createSwapChain(renderWindow, 2, plume::RenderFormat::B8G8R8A8_UNORM, 2);
    swapChain->resize();

    createFramebuffers();

    fence = renderContext.device->createCommandFence();
    acquireSemaphore = renderContext.device->createCommandSemaphore();

    instance = this;
}

void Graphics::render() {
    static unsigned int imageIndex{ 0 };

    swapChain->acquireTexture(acquireSemaphore.get(), &imageIndex);
    renderContext.swapChainTexture = swapChain->getTexture(imageIndex);
    renderContext.swapChainFrameBuffer = framebuffers[imageIndex].get();

    for (auto& x : pipelineWorkers) x.execute(renderContext);
    //for (auto& x : pipelineWorkers) x.hold();

    while (releaseSemaphores.size() < swapChain->getTextureCount())
        releaseSemaphores.emplace_back(renderContext.device->createCommandSemaphore());

    plume::RenderCommandSemaphore* waitSemaphore = acquireSemaphore.get();
    plume::RenderCommandSemaphore* signalSemaphore = releaseSemaphores[imageIndex].get();

    renderContext.commandQueue->executeCommandLists((const plume::RenderCommandList**)commandLists.data(), (unsigned int)commandLists.size(), &waitSemaphore, 1u, &signalSemaphore, 1u, fence.get());

    swapChain->present(imageIndex, &signalSemaphore, 1);
    renderContext.commandQueue->waitForCommandFence(fence.get());
}

void Graphics::shutdown() {
    if (auto* vkDevice = dynamic_cast<plume::VulkanDevice*>(renderContext.device.get()))
        vkDeviceWaitIdle(vkDevice->vk);

    depthTextureViews.clear();
    depthTextures.clear();

    for (auto* pipeline : pipelines) {
        pipeline->shutdown();
        pipeline->commandList.reset();
        delete pipeline;
    }

    for (auto* mdl : models)
        delete mdl;

    for (auto* mesh : meshResources) {
        mesh->shutdown();
        delete mesh;
    }

    for (const auto& [name, shader] : shaderResources) {
        shader->shutdown();
        delete shader;
    }

    fence.reset();
    acquireSemaphore.reset();
    releaseSemaphores.clear();

    framebuffers.clear();
    swapChain.reset();

    renderContext.commandQueue.reset();
    renderContext.device.reset();
    renderContext.renderInterface.reset();
}

void Graphics::resize() {
    swapChain->resize();
    createFramebuffers();
}

void Graphics::addPipeline(Pipeline* pipeline) {
    pipeline->commandList = renderContext.commandQueue->createCommandList();
    pipelines.push_back(pipeline);
    commandLists.push_back(pipeline->commandList.get());
    pipeline->init(renderContext);

    auto& worker = pipelineWorkers.emplace_back();
    worker.init(pipeline);
}

ShaderResource* Graphics::registerShaderResource(const char* name, const ShaderDescription& description) {
    ShaderResource* shader = new ShaderResource{};
    shader->init(description, renderContext);
    shaderResources[name] = shader;
    return shader;
}
