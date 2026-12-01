#include "texture.h"
#include "graphics.h"
#include "helpers.h"

#define PITCH_ALIGNMENT 0x100

void TextureResource::init(const TextureDescription& description, RenderContext& context) {
    texture = context.device->createTexture(
        plume::RenderTextureDesc::Texture(
            description.textureDimension, 
            description.width, description.height, 
            1, 1, 1, 
            description.textureFormat
        )
    );

    plume::RenderTextureViewDesc textureViewDesc{};
    textureViewDesc.format = description.textureFormat;
    textureViewDesc.dimension = (plume::RenderTextureViewDimension)(int)description.textureDimension;
    textureViewDesc.mipLevels = 1;
    textureViewDesc.arraySize = 1;
    textureView = texture->createTextureView(textureViewDesc);

    plume::RenderSamplerDesc samplerDesc{};
    samplerDesc.anisotropyEnabled = true;
    sampler = context.device->createSampler(samplerDesc);

    unsigned int rowPitch = (description.width * 4 + PITCH_ALIGNMENT - 1) & ~(PITCH_ALIGNMENT - 1);

    std::unique_ptr<plume::RenderBuffer> buffer = createBuffer(context, description.data, description.size);

    std::unique_ptr<plume::RenderCommandList> cmdList = context.commandQueue->createCommandList();
    cmdList->begin();

    cmdList->barriers(plume::RenderBarrierStage::COPY, plume::RenderTextureBarrier{ texture.get(), plume::RenderTextureLayout::COPY_DEST });
    cmdList->copyTextureRegion(
        plume::RenderTextureCopyLocation::Subresource(texture.get()),
        plume::RenderTextureCopyLocation::PlacedFootprint(buffer.get(), description.textureFormat, description.width, description.height, 1, rowPitch / 4)
    );

    cmdList->end();

    std::unique_ptr<plume::RenderCommandFence> fence = context.device->createCommandFence();

    context.commandQueue->executeCommandLists(cmdList.get(), fence.get());
    context.commandQueue->waitForCommandFence(fence.get());
}

void TextureResource::shutdown() {
    sampler.reset();

    textureView.reset();
    texture.reset();
}
