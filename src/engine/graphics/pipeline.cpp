#include "pipeline.h"

void Pipeline::execute(RenderContext& context) {
    if (pipelineInfo.camera)
        pipelineInfo.viewportData = pipelineInfo.camera->getViewportData();

    commandList->begin();
    commandList->resetQueryPool(queryPool, 2, 2);
    commandList->writeTimestamp(queryPool, 2);

    computeCommandList->begin();
    computeCommandList->resetQueryPool(queryPool, 0, 2);
    computeCommandList->writeTimestamp(queryPool, 0);

    commandList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderTextureBarrier{ context.swapChainTexture, plume::RenderTextureLayout::COLOR_WRITE });

    commandList->setFramebuffer(context.swapChainFrameBuffer);

    render(context);

    commandList->barriers(plume::RenderBarrierStage::NONE, plume::RenderTextureBarrier{ context.swapChainTexture, plume::RenderTextureLayout::PRESENT });

    computeCommandList->writeTimestamp(queryPool, 1);
    computeCommandList->end();

    commandList->writeTimestamp(queryPool, 3);
    commandList->end();
}
