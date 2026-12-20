#include "pipeline-worker.h"
#include "pipeline.h"
#include "graphics.h"

void PipelineWorker::init(Pipeline* pipeline) {
    this->pipeline = pipeline;
}

void executePipeline(Pipeline* pipeline, RenderContext& context) {
    pipeline->commandList = pipeline->commandLists[context.currentFrame].get();
    pipeline->computeCommandList = pipeline->computeCommandLists[context.currentFrame].get();
    pipeline->execute(context);
}

void PipelineWorker::execute(RenderContext& context) {
    //workerThread = std::thread{ executePipeline, pipeline, std::ref(context) };
    executePipeline(pipeline, context);
}

void PipelineWorker::hold() {
    if (workerThread.joinable())
        workerThread.join();
}
