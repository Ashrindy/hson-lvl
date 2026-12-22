#include "pipeline-worker.h"
#include "pipeline.h"
#include "graphics.h"

void PipelineWorker::init(Pipeline* pipeline) {
    this->pipeline = pipeline;
}

void executePipeline(Pipeline* pipeline, RenderContext& context) {
    pipeline->commandList = pipeline->commandLists[context.currentFrame].get();
    pipeline->computeCommandList = pipeline->computeCommandLists[context.currentFrame].get();
    pipeline->queryPool = pipeline->queryPools[context.currentFrame].get();
    pipeline->execute(context);
}

void PipelineWorker::execute(RenderContext& context) {
    //workerThread = std::thread{ executePipeline, pipeline, std::ref(context) };
    executePipeline(pipeline, context);
}

void PipelineWorker::queryPools(RenderContext& renderContext) {
    auto* queryPool = pipeline->queryPools[renderContext.currentFrame].get();
    queryPool->queryResults();
    const uint64_t* stamps = queryPool->getResults();
    pipeline->computeTime.set(double(stamps[1] - stamps[0]) / 1'000'000.0);
    pipeline->graphicsTime.set(double(stamps[3] - stamps[2]) / 1'000'000.0);
}

void PipelineWorker::hold() {
    if (workerThread.joinable())
        workerThread.join();
}
