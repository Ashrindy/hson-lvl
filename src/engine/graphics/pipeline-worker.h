#pragma once

class Pipeline;
struct RenderContext;

class PipelineWorker {
public:
    std::thread workerThread{};
    Pipeline* pipeline{ nullptr };

    void init(Pipeline* pipeline);
    void execute(RenderContext& renderContext);
    void queryPools(RenderContext& renderContext);
    void hold();
};
