#include "helpers.h"
#include "graphics.h"

std::unique_ptr<plume::RenderBuffer> createBuffer(RenderContext& renderContext, void* data, size_t size, bool isIndex, plume::RenderBufferFlags flags) {
    if (size == 0) return {};

    auto desc = plume::RenderBufferDesc::VertexBuffer(size, plume::RenderHeapType::UPLOAD, flags);
    if (isIndex)
        desc = plume::RenderBufferDesc::IndexBuffer(size, plume::RenderHeapType::UPLOAD, flags);

    std::unique_ptr<plume::RenderBuffer> buffer = renderContext.device->createBuffer(desc);

    if (data) {
        void* bufferData = buffer->map();
        memcpy(bufferData, data, size);
        buffer->unmap();
    }

    return std::move(buffer);
}