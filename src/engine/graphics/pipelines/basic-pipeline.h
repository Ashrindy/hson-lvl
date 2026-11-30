#pragma once
#include "../pipeline.h"

class BasicPipeline : public Pipeline, public GraphicsListener {
public:
    std::unique_ptr<plume::RenderBuffer> mainCBuffer;
    /*std::unique_ptr<plume::RenderTexture> screenTex;
	std::unique_ptr<plume::RenderTexture> screenDTex;
	std::unique_ptr<plume::RenderTextureView> screenDTexView;
	std::unique_ptr<plume::RenderFramebuffer> screenFb;
    std::unique_ptr<plume::RenderDescriptorSet> screenDs;*/

    virtual void init(RenderContext& context) override;
    virtual void render(RenderContext& context) override;
    //virtual void execute(RenderContext& context) override;
    virtual void shutdown() override;
    virtual void shaderResourceAdded(const char* name, ShaderResource* meshResource) override;
};
