#include "model.h"
#include "graphics.h"
#include "helpers.h"

void Model::init(const ModelDescription& description, RenderContext& context) {
    meshResources = description.meshResources;
    instances = description.instances;

    initializedInstanced = (instances.size() > 1) || description.instanced;
    lodCount = description.meshResources[0]->lodSets.size();

    unsigned int index{ 0 };
    for (const auto& [name, instance] : instances) {
        auto& instanceInfo = instanceInfos[name];
        for (auto* meshResource : meshResources) {
            auto& aabb = instanceInfo.aabbs.emplace_back();
            aabb = meshResource->aabb;
            aabb.transform(instance.worldMatrix);
        }
        instanceInfo.bufferIndex = index;
        index++;
    }

    updateInstanceBuffer(context);
}

void Model::updateInstanceBuffer(RenderContext& context) {
    if (isInstanced()) {
        if (instanceBuffer.size() != instances.size()) {
            createInstanceBuffer();
            unsigned int instanceSize{ (unsigned int)(instances.size() * sizeof(ModelInstance)) };
            instanceDataBuffer = createBuffer(context, instanceBuffer.data(), instanceSize, false);
            instanceDataBufferView = plume::RenderVertexBufferView{ { instanceDataBuffer.get() }, instanceSize };
            instanceBufferDirty |= true;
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

    unsigned int index{ 0 };
    for (const auto& [name, instance] : instances) {
        auto& instanceInfo = instanceInfos[name];
        if (instanceInfo.visible) {
            instanceInfo.bufferIndex = index;
            instanceBuffer.emplace_back(instance);
            index++;
        }
    }
}

void Model::setWorldMatrix(const std::string& name, const glm::mat4x4& worldMatrix) {
    unsigned int instanceIndex = instanceInfos[name].bufferIndex;
    auto& instance = instances[name];
    instance.worldMatrix = worldMatrix;

    auto& instanceInfo = instanceInfos[name];
    for (auto* meshResource : meshResources) {
        auto& aabb = instanceInfo.aabbs.emplace_back();
        aabb = meshResource->aabb;
        aabb.transform(instance.worldMatrix);
    }

    if (isInstanced()) {
        instanceBuffer[instanceIndex].worldMatrix = worldMatrix;
        updateGPUInstanceBuffer(instanceIndex);
    }
}

void Model::setColor(const std::string& name, const glm::vec4& color) {
    unsigned int instanceIndex = instanceInfos[name].bufferIndex;
    auto& instance = instances[name];
    instance.color = color;

    if (isInstanced()) {
        instanceBuffer[instanceIndex].color = color;
        updateGPUInstanceBuffer(instanceIndex);
    }
}

void Model::addInstance(const std::string& name, const glm::mat4x4& worldMatrix, const glm::vec4& color) {
    if (instances.contains(name)) return;

    auto& instance = instances[name];
    instance.worldMatrix = worldMatrix;
    instance.color = color;
    auto& instanceInfo = instanceInfos[name];
    for (auto* meshResource : meshResources) {
        auto& aabb = instanceInfo.aabbs.emplace_back();
        aabb = meshResource->aabb;
        aabb.transform(instance.worldMatrix);
    }

    updateInstanceBuffer(Graphics::instance->renderContext);
}

void Model::addInstances(const std::unordered_map<std::string, ModelInstance>& newInstances) {
    instances.insert(newInstances.begin(), newInstances.end());

    for (const auto& [name, instance] : newInstances) {
        auto& instanceInfo = instanceInfos[name];
        for (auto* meshResource : meshResources) {
            auto& aabb = instanceInfo.aabbs.emplace_back();
            aabb = meshResource->aabb;
            aabb.transform(instance.worldMatrix);
        }
    }

    updateInstanceBuffer(Graphics::instance->renderContext);
}

void Model::removeInstance(const std::string& name) {
    if (!instances.contains(name)) return;

    instances.erase(name);

    updateInstanceBuffer(Graphics::instance->renderContext);
}

static const glm::mat4x4 defaultValue{ 1 };

const glm::mat4x4& Model::getWorldMatrix(const std::string& name) {
    if (!instances.contains(name)) return defaultValue;

    return instances[name].worldMatrix;
}

void Model::setVisibility(const std::string& name, bool visible) {
    if (!instances.contains(name)) return;

    auto& instanceInfo = instanceInfos[name];
    if (instanceInfo.visible != visible) {
        instanceInfo.visible = visible;
        updateInstanceBuffer(Graphics::instance->renderContext);
    }
}

void Model::changeInstanceName(const std::string& oldName, const std::string& newName) {
    instances[newName] = instances[oldName];
    instanceInfos[newName] = instanceInfos[oldName];
    instances.erase(oldName);
    instanceInfos.erase(oldName);
}
