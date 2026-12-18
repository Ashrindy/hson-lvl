#include "compute.h"
#include "graphics.h"

void Compute::init(const ComputeDescription& description, RenderContext& renderContext) {
    shaderResource = description.shaderResource;

    plume::RenderComputePipelineDesc computePipelineDesc{ 
        shaderResource->pipelineLayout.get(), 
        shaderResource->computeShader.get(), 
        description.threadGroupSizeX, 
        description.threadGroupSizeY, 
        description.threadGroupSizeZ 
    };

    pipeline = renderContext.device->createComputePipeline(computePipelineDesc);

    if (description.buffers.size() == 0) return;

    unsigned int bufferIdx{ 0 };
    unsigned int descriptorIdx{ 0 };
    for (auto& descSet : shaderResource->descriptorDescs) {
        for (unsigned int i = 0; i < descSet.descriptorRangesCount; i++) {
            auto& desc = descSet.descriptorRanges[i];
            if (desc.type == plume::RenderDescriptorRangeType::READ_WRITE_STRUCTURED_BUFFER) {
                auto* buffer = description.buffers[bufferIdx];
                descriptors[descriptorIdx]->setBuffer(desc.binding, buffer);
                bufferIdx++;
            }
        }
        descriptorIdx++;
    }
}

void Compute::shutdown() {
    pipeline.reset();
}
