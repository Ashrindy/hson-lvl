#pragma once
#include <plume_render_interface.h>

struct TextureDescription {
    void* data{ nullptr };
    size_t size{ 0 };
    unsigned int width{ 0 }, height{ 0 };
    plume::RenderFormat textureFormat{};
    plume::RenderTextureDimension textureDimension{};
};

struct RenderContext;

class TextureResource {
public:
    std::unique_ptr<plume::RenderTexture> texture{};
    std::unique_ptr<plume::RenderTextureView> textureView{};
    std::unique_ptr<plume::RenderSampler> sampler{};

    void init(const TextureDescription& description, RenderContext& context);
    void shutdown();
};
