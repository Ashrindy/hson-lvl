#include "model.h"
#include "graphics.h"
#include "helpers.h"

void Model::init(const ModelDescription& description, RenderContext& context) {
    meshResources = description.meshResources;
    instances = description.instances;

    for (auto& instance : instances) {
        auto& aabbs = meshAabbs.emplace_back();
        for (auto* meshResource : meshResources) {
            auto& aabb = aabbs.emplace_back();
            aabb = meshResource->aabb;
            aabb.transform(instance.worldMatrix);
        }
    }

    if (instances.size() > 1) {
        unsigned int instanceSize{ (unsigned int)(instances.size() * sizeof(ModelInstance)) };
        instanceDataBuffer = createBuffer(context, instances.data(), instanceSize);
        instanceDataBufferView = plume::RenderVertexBufferView{ { instanceDataBuffer.get() }, instanceSize };
    }
}
