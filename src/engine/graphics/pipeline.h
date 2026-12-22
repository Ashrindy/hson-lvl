#pragma once
#include "graphics.h"
#include "../camera.h"

struct PipelineInfo {
    Camera* camera{ nullptr };
    ViewportData viewportData{};

    inline bool operator==(const PipelineInfo& other) const {
		return viewportData == other.viewportData;
	}
};

class Pipeline {
public:
    std::unique_ptr<plume::RenderCommandList> commandLists[FRAMES_IN_FLIGHT];
    std::unique_ptr<plume::RenderCommandList> computeCommandLists[FRAMES_IN_FLIGHT];
    plume::RenderCommandList* commandList;
    plume::RenderCommandList* computeCommandList;
    PipelineInfo pipelineInfo{};
    std::unique_ptr<plume::RenderQueryPool> queryPools[FRAMES_IN_FLIGHT]{};
    plume::RenderQueryPool* queryPool;
    TimeMeasure<> computeTime{};
    TimeMeasure<> graphicsTime{};

    virtual void init(RenderContext& context) = 0;
    virtual void render(RenderContext& context) = 0;
    virtual void execute(RenderContext& context);
    virtual void shutdown() = 0;
    virtual const char* getName() const = 0;
    virtual ~Pipeline() = default;
};
