#pragma once
#include <plume_render_interface.h>

struct RenderContext {
    std::unique_ptr<plume::RenderInterface> renderInterface;
    std::unique_ptr<plume::RenderDevice> device;
	std::unique_ptr<plume::RenderCommandQueue> commandQueue;
    plume::RenderTexture* swapChainTexture;
    plume::RenderFramebuffer* frameBuffer;

    void init();
};

class Pipeline {
public:
    std::unique_ptr<plume::RenderCommandList> commandList;

    virtual void init(RenderContext& context) = 0;
    virtual void render(RenderContext& context) = 0;
    virtual void execute(RenderContext& context);
    virtual void shutdown() = 0;
    virtual ~Pipeline() = default;
};

class Graphics {
public:
    RenderContext renderContext;

    plume::RenderWindow renderWindow{};

    std::unique_ptr<plume::RenderSwapChain> swapChain;
    std::vector<std::unique_ptr<plume::RenderFramebuffer>> framebuffers;

    std::unique_ptr<plume::RenderCommandFence> fence;
    std::unique_ptr<plume::RenderCommandSemaphore> acquireSemaphore;
	std::vector<std::unique_ptr<plume::RenderCommandSemaphore>> releaseSemaphores;

    std::vector<plume::RenderCommandList*> commandLists;
    std::vector<Pipeline*> pipelines;

    void init();
    void render();
    void shutdown();
    
    void addPipeline(Pipeline* pipeline);
    template<typename T>
    inline void addPipeline() {
        addPipeline(new T{});
    }

    static Graphics* instance;
};
