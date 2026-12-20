#include "pipeline.h"

void Pipeline::execute(RenderContext& context) {
    if (pipelineInfo.camera)
        pipelineInfo.viewportData = pipelineInfo.camera->getViewportData();

    commandList->begin();
    computeCommandList->begin();
    commandList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderTextureBarrier{ context.swapChainTexture, plume::RenderTextureLayout::COLOR_WRITE });

    commandList->setFramebuffer(context.swapChainFrameBuffer);

    render(context);

    commandList->barriers(plume::RenderBarrierStage::NONE, plume::RenderTextureBarrier{ context.swapChainTexture, plume::RenderTextureLayout::PRESENT });

    computeCommandList->end();
    commandList->end();
}
