#pragma once
#include "../graphics.h"

class ImGuiPipeline : public Pipeline {
public:
    virtual void init(RenderContext& context) override;
    virtual void render(RenderContext& context) override;
    virtual void shutdown() override;
};
