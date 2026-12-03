#include "model.h"
#include "graphics.h"
#include "helpers.h"

void Model::init(const ModelDescription& description, RenderContext& context) {
    meshResources = description.meshResources;
    instances = description.instances;

    unsigned int index{ 0 };
    for (const auto& [name, instance] : instances) {
        auto& aabbs = meshAabbs.emplace_back();
        for (auto* meshResource : meshResources) {
            auto& aabb = aabbs.emplace_back();
            aabb = meshResource->aabb;
            aabb.transform(instance.worldMatrix);
        }
        instanceIndices[name] = index;
        index++;
    }

    updateInstanceBuffer(context);
}

void Model::updateInstanceBuffer(RenderContext& context) {
    if (instances.size() > 1) {
        if (instanceBuffer.size() != instances.size()) {
            createInstanceBuffer();
            unsigned int instanceSize{ (unsigned int)(instances.size() * sizeof(ModelInstance)) };
            instanceDataBuffer = createBuffer(context, instanceBuffer.data(), instanceSize);
            instanceDataBufferView = plume::RenderVertexBufferView{ { instanceDataBuffer.get() }, instanceSize };
        }
    }
}

void Model::updateGPUInstanceBuffer() {
    auto* mappedData = (ModelInstance*)instanceDataBuffer->map();
    memcpy(mappedData, instanceBuffer.data(), instanceBuffer.size() * sizeof(ModelInstance));
    instanceDataBuffer->unmap();
}

void Model::updateGPUInstanceBuffer(unsigned int index) {
    auto* mappedData = (ModelInstance*)instanceDataBuffer->map();
    mappedData[index] = instanceBuffer[index];
    instanceDataBuffer->unmap();
}

void Model::createInstanceBuffer() {
    instanceBuffer.clear();
    instanceIndices.clear();

    unsigned int index{ 0 };
    for (const auto& [name, instance] : instances) {
        instanceBuffer.emplace_back(instance);
        instanceIndices[name] = index;
        index++;
    }
}

void Model::setWorldMatrix(const std::string& name, const glm::mat4x4& worldMatrix) {
    unsigned int instanceIndex = instanceIndices[name];
    auto& instance = instances[name];
    instance.worldMatrix = worldMatrix;
    if (instances.size() > 1) {
        instanceBuffer[instanceIndex].worldMatrix = worldMatrix;
        updateGPUInstanceBuffer(instanceIndex);
    }
}

void Model::addInstance(const std::string& name, const glm::mat4x4& worldMatrix) {
    if (instances.contains(name)) return;

    auto& instance = instances[name];
    instance.worldMatrix = worldMatrix;

    updateInstanceBuffer(Graphics::instance->renderContext);
}

void Model::removeInstance(const std::string& name) {
    if (!instances.contains(name)) return;

    instances.erase(name);

    updateInstanceBuffer(Graphics::instance->renderContext);
}

const glm::mat4x4& Model::getWorldMatrix(const std::string& name) {
    if (!instances.contains(name)) return {};

    return instances[name].worldMatrix;
}
