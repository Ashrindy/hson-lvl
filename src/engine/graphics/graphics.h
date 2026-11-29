#pragma once
#include <plume_render_interface.h>
#include "model.h"
#include "pipeline-worker.h"

class Pipeline;

struct RenderContext {
    std::unique_ptr<plume::RenderInterface> renderInterface;
    std::unique_ptr<plume::RenderDevice> device;
	std::unique_ptr<plume::RenderCommandQueue> commandQueue;
    plume::RenderTexture* swapChainTexture;
    plume::RenderFramebuffer* swapChainFrameBuffer;

    void init();
};

class Graphics {
public:
    RenderContext renderContext;

    plume::RenderWindow renderWindow{};

    std::unique_ptr<plume::RenderSwapChain> swapChain;
    std::vector<std::unique_ptr<plume::RenderTexture>> depthTextures;
    std::vector<std::unique_ptr<plume::RenderTextureView>> depthTextureViews;
    std::vector<std::unique_ptr<plume::RenderFramebuffer>> framebuffers;

    std::unique_ptr<plume::RenderCommandFence> fence;
    std::unique_ptr<plume::RenderCommandSemaphore> acquireSemaphore;
	std::vector<std::unique_ptr<plume::RenderCommandSemaphore>> releaseSemaphores;

    std::vector<plume::RenderCommandList*> commandLists;
    std::vector<Pipeline*> pipelines;
    std::vector<PipelineWorker> pipelineWorkers;

    std::unordered_map<std::string, ShaderResource*> shaderResources;
    std::vector<MeshResource*> meshResources;
    std::vector<Model*> models;

    void init();
    void render();
    void shutdown();
    void resize();
    
    void addPipeline(Pipeline* pipeline);
    template<typename T>
    inline T* addPipeline() {
        auto* pipeline = new T{};
        addPipeline(pipeline);
        return pipeline;
    }

    ShaderResource* registerShaderResource(const char* name, const ShaderDescription& description);
    inline ShaderResource* getShaderResource(const char* name) {
        return shaderResources[name];
    }

    static Graphics* instance;

private:
    void createFramebuffers();
};
