#pragma once
#include <plume_render_interface.h>

struct RenderContext;

static int getStride(const std::vector<plume::RenderInputElement>& layout) {
    if (layout.size() == 0) return 0;

    auto& lastElem = layout[layout.size() - 1];
    return lastElem.alignedByteOffset + plume::RenderFormatSize(lastElem.format);;
}

std::unique_ptr<plume::RenderBuffer> createBuffer(RenderContext& renderContext, void* data, size_t size, bool isIndex = false, plume::RenderBufferFlags flags = 0);
