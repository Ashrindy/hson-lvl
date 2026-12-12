#include "helpers.h"
#include "graphics.h"

std::unique_ptr<plume::RenderBuffer> createBuffer(RenderContext& renderContext, void* data, size_t size) {
    if (size == 0) return {};

    std::unique_ptr<plume::RenderBuffer> buffer = renderContext.device->createBuffer(plume::RenderBufferDesc::VertexBuffer(size, plume::RenderHeapType::UPLOAD));
    void* bufferData = buffer->map();
    memcpy(bufferData, data, size);
    buffer->unmap();

    return std::move(buffer);
}