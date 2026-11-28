#pragma once
#include "../pipeline.h"

class BasicPipeline : public Pipeline {
public:
    std::unique_ptr<plume::RenderBuffer> mainCBuffer{};

    virtual void init(RenderContext& context) override;
    virtual void render(RenderContext& context) override;
    virtual void shutdown() override;
};
