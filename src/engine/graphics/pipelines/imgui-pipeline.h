#pragma once
#include "../pipeline.h"
#include "basic-pipeline.h"

class ImGuiPipeline : public Pipeline {
public:
    BasicPipeline* basicPipeline{ nullptr };

    virtual void init(RenderContext& context) override;
    virtual void render(RenderContext& context) override;
    virtual void shutdown() override;
    virtual const char* getName() const { return "ImGuiPipeline"; }
};
