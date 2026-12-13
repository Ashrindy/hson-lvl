#pragma once
#include <plume_render_interface.h>
#include "shader.h"
#include "texture.h"
#include "aabb.h"

struct MeshDescription {
    unsigned char* vertices{ nullptr };
    size_t vertexCount{ 0 };
    std::vector<plume::RenderInputElement> vertexLayout{};
    int vertexStride{ -1 };
    unsigned short* indices{ nullptr };
    size_t indexCount{ 0 };
    ShaderResource* shaderResource{ nullptr };
    std::vector<plume::RenderInputSlot> inputSlots{};
    std::vector<TextureResource*> textures{};
    bool enableAlphaBlending{ false };
    bool enableBackCulling{ true };
    bool wireframe{ false };
    bool depthWriting{ true };
};

class MeshResource {
public:
    unsigned char* vertices{ nullptr };
    size_t vertexCount{ 0 };

    std::vector<plume::RenderInputElement> vertexLayout{};
    int vertexStride{ 0 };

    std::unique_ptr<plume::RenderBuffer> vertexBuffer{};
    plume::RenderVertexBufferView vertexBufferView{};

    unsigned short* indices{ nullptr };
    size_t indexCount{ 0 };

    std::unique_ptr<plume::RenderBuffer> indexBuffer{};
	plume::RenderIndexBufferView indexBufferView{};

    std::vector<plume::RenderInputSlot> inputSlots{};
    ShaderResource* shaderResource{ nullptr };
    std::unique_ptr<plume::RenderPipeline> pipeline{};
    AABB aabb{};

    std::vector<std::unique_ptr<plume::RenderDescriptorSet>> descriptors{};
    std::vector<TextureResource*> textures{};
    bool transparent{ false };

    void init(const MeshDescription& description, RenderContext& renderContext);
    void shutdown();
};
