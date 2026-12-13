#include "texture.h"
#include "graphics.h"
#include "helpers.h"

void TextureResource::init(const TextureDescription& description, RenderContext& context) {
    size_t mipCount{ Graphics::instance->enabledMipmaps ? description.mipmaps.size() : 1 };

    texture = context.device->createTexture(
        plume::RenderTextureDesc::Texture(
            description.textureDimension, 
            description.width, description.height, 
            1, mipCount, 1, 
            description.textureFormat
        )
    );

    plume::RenderTextureViewDesc textureViewDesc{};
    textureViewDesc.format = description.textureFormat;
    textureViewDesc.dimension = (plume::RenderTextureViewDimension)(int)description.textureDimension;
    textureViewDesc.mipLevels = mipCount;
    textureViewDesc.arraySize = 1;
    textureView = texture->createTextureView(textureViewDesc);

    plume::RenderSamplerDesc samplerDesc{};
    samplerDesc.anisotropyEnabled = true;
    samplerDesc.maxAnisotropy = 4;
    samplerDesc.maxLOD = 1000.0f;
    sampler = context.device->createSampler(samplerDesc);

    size_t dataSize{ 0 };
    for (size_t x = 0; x < mipCount; x++)
        dataSize += description.mipmaps[x].second;

    std::unique_ptr<plume::RenderBuffer> buffer = context.device->createBuffer(plume::RenderBufferDesc::UploadBuffer(dataSize));
    void* bufferData = buffer->map();
    for (size_t x = 0; x < mipCount; x++) {
        auto& mip = description.mipmaps[x];
        memcpy(bufferData, mip.first, mip.second);
        bufferData = (void*)((size_t)bufferData + mip.second);
    }
    buffer->unmap();

    std::unique_ptr<plume::RenderCommandList> cmdList = context.copyCommandQueue->createCommandList();
    cmdList->begin();

    cmdList->barriers(plume::RenderBarrierStage::COPY, plume::RenderTextureBarrier{ texture.get(), plume::RenderTextureLayout::COPY_DEST });
    size_t currentDataOffset{ 0 };
    unsigned int width{ description.width }, height{ description.height };
    for (size_t i = 0; i < mipCount; i++) {
        if (width == 0)
            width = 1;

        if (height == 0)
            height = 1;

        auto& mip = description.mipmaps[i];
        cmdList->copyTextureRegion(
            plume::RenderTextureCopyLocation::Subresource(texture.get(), i),
            plume::RenderTextureCopyLocation::PlacedFootprint(buffer.get(), description.textureFormat, width, height, 1, 0, currentDataOffset)
        );
        currentDataOffset += mip.second;
        width /= 2;
        height /= 2;
    }
    cmdList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderTextureBarrier{ texture.get(), plume::RenderTextureLayout::SHADER_READ });

    cmdList->end();

    std::unique_ptr<plume::RenderCommandFence> fence = context.device->createCommandFence();

    context.copyCommandQueue->executeCommandLists(cmdList.get(), fence.get());
    context.copyCommandQueue->waitForCommandFence(fence.get());
}

void TextureResource::shutdown() {
    sampler.reset();

    textureView.reset();
    texture.reset();
}
