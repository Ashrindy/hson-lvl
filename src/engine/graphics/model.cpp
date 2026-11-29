#include "model.h"
#include "graphics.h"
#include "helpers.h"

void Model::init(const ModelDescription& description, RenderContext& context) {
    meshResource = description.meshResource;
    instances = description.instances;

    if (instances.size() > 1) {
        unsigned int instanceSize{ (unsigned int)(instances.size() * sizeof(ModelInstance)) };
        instanceDataBuffer = createBuffer(context, instances.data(), instanceSize);
        instanceDataBufferView = plume::RenderVertexBufferView{ { instanceDataBuffer.get() }, instanceSize };
    }
}
