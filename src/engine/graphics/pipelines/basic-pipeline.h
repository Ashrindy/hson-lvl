#pragma once
#include "../pipeline.h"

struct MainCBuffer {
    glm::mat4x4 viewMat;
    glm::mat4x4 projMat;
};

class BasicPipeline : public Pipeline, public GraphicsListener {
public:
    std::unique_ptr<plume::RenderBuffer> mainCBuffer;
    MainCBuffer* mappedGpuMemory{ nullptr };
    PipelineInfo prevPipelineInfo{};
    /*std::unique_ptr<plume::RenderTexture> screenTex;
	std::unique_ptr<plume::RenderTexture> screenDTex;
	std::unique_ptr<plume::RenderTextureView> screenDTexView;
	std::unique_ptr<plume::RenderFramebuffer> screenFb;
    std::unique_ptr<plume::RenderDescriptorSet> screenDs;
    unsigned int width{ 1280 }, height{ 720 };*/

    virtual void init(RenderContext& context) override;
    virtual void render(RenderContext& context) override;
    //virtual void execute(RenderContext& context) override;
    virtual void shutdown() override;
    virtual void meshResourceAdded(MeshResource* meshResource) override;
    virtual const char* getName() const { return "BasicPipeline"; }
    //void resize(unsigned int width, unsigned int height, RenderContext& context);
};
