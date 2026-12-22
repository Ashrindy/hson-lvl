#pragma once
#include <plume_render_interface.h>
#include "model.h"
#include "mesh.h"
#include "shader.h"
#include "pipeline-worker.h"

#define FRAMES_IN_FLIGHT 2

class Pipeline;

struct RenderContext {
    std::unique_ptr<plume::RenderInterface> renderInterface;
    std::unique_ptr<plume::RenderDevice> device;
	std::unique_ptr<plume::RenderCommandQueue> commandQueue;
	std::unique_ptr<plume::RenderCommandQueue> copyCommandQueue;
	std::unique_ptr<plume::RenderCommandQueue> computeCommandQueue;
    plume::RenderTexture* swapChainTexture;
    plume::RenderFramebuffer* swapChainFrameBuffer;
    int currentFrame{ 0 };
    unsigned int width{ 1280 }, height{ 720 };

    void init();
};

class GraphicsListener {
public:
    virtual void meshResourceAdded(MeshResource* resource) {}
    virtual void modelResourceAdded(Model* resource) {}
    virtual void shaderResourceAdded(const char* name, ShaderResource* resource) {}
};

class Graphics {
public:
    RenderContext renderContext;

    plume::RenderWindow renderWindow{};

    std::unique_ptr<plume::RenderSwapChain> swapChain;
    std::vector<std::unique_ptr<plume::RenderTexture>> depthTextures;
    std::vector<std::unique_ptr<plume::RenderTextureView>> depthTextureViews;
    std::vector<std::unique_ptr<plume::RenderFramebuffer>> framebuffers;

    std::unique_ptr<plume::RenderCommandFence> fences[FRAMES_IN_FLIGHT];
    std::unique_ptr<plume::RenderCommandFence> computeFences[FRAMES_IN_FLIGHT];
    std::unique_ptr<plume::RenderCommandSemaphore> acquireSemaphores[FRAMES_IN_FLIGHT];
    std::unique_ptr<plume::RenderCommandSemaphore> computeSemaphores[FRAMES_IN_FLIGHT];
	std::unique_ptr<plume::RenderCommandSemaphore> releaseSemaphores[FRAMES_IN_FLIGHT];

    std::vector<plume::RenderCommandList*> commandLists[FRAMES_IN_FLIGHT];
    std::vector<plume::RenderCommandList*> computeCommandLists[FRAMES_IN_FLIGHT];
    std::vector<Pipeline*> pipelines;
    std::vector<PipelineWorker> pipelineWorkers;

    bool enabledMipmaps{ true };
    // TODO: Think of a way to properly handle the resources, perhaps moving to shared_ptr or any kind of refcounting could help..?
    // Unless we do it dirty, and always clear the resources after closing a stage..
    std::unordered_map<std::string, ShaderResource*> shaderResources;
    std::unordered_map<std::string, TextureResource*> textureResources;
    std::vector<MeshResource*> meshResources;
    std::unordered_map<std::string, Model*> models;
    std::vector<Model*> transparentModels;

    std::vector<GraphicsListener*> listeners{};
    std::string gpuName{};
    std::string cpuName{};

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
    void addListener(GraphicsListener* listener);
    void removeListener(GraphicsListener* listener);

    MeshResource* registerMeshResource(const MeshDescription& description);
    ShaderResource* registerShaderResource(const char* name, const ShaderDescription& description);
    inline ShaderResource* getShaderResource(const char* name) { return shaderResources[name]; }
    inline ShaderResource* getShaderResource(const std::string& name) { return shaderResources[name]; }
    TextureResource* registerTextureResource(const char* name, const TextureDescription& description);
    inline TextureResource* getTextureResource(const char* name) { return textureResources[name]; }
    inline TextureResource* getTextureResource(const std::string& name) { return textureResources[name]; }
    Model* registerModel(const char* name, const ModelDescription& description);
    inline Model* registerModel(const std::string& name, const ModelDescription& description) { return registerModel(name.c_str(), description); }
    void registerModel(const char* name, Model* model);
    inline void registerModel(const std::string& name, Model* model) { registerModel(name.c_str(), model); }
    inline Model* getModel(const char* name) { return models[name]; }
    inline Model* getModel(const std::string& name) { return models[name]; }

    static Graphics* instance;

private:
    void createFramebuffers();
};
