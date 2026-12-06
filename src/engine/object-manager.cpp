#include "object-manager.h"
#include "../app.h"
#include "../io/hedgelib-helpers.h"
#include <hedgelib/hl_math.h>

void Object::create(const std::string& layerName, const hl::guid& guid) {
    this->guid = guid;
    parentLayerName = layerName;

    auto& objectManager = Application::instance->objectManager;
    auto& objectLayer = objectManager.layers[layerName];

    auto& hsonObject = objectLayer.hson.objects[guid];

    model = Application::instance->graphics.getModel("HLVL_CUBE");
    localMatrix = glm::translate({ 1 }, CONV_HL_MATH(glm::vec3, hsonObject.position.value()));
    glm::quat rotation{ 1, 0, 0, 0, };
    if (hsonObject.rotation.has_value())
        rotation = CONV_HL_MATH(glm::quat, hsonObject.rotation.value());
    localMatrix *= glm::toMat4(rotation) * glm::scale({ 1 }, glm::vec3{ 1, 1, 1 });
	glm::mat4x4 flipX{ 1 };
	flipX[0][0] = -1;
	localMatrix = flipX * localMatrix * flipX;

    if (!hsonObject.parentID.has_value()) {
        worldMatrix = localMatrix;
        model->addInstance(guid.as_string(), worldMatrix);
    }
}

void Object::resolve() {
    worldMatrix = getAbsoluteMatrix();

    model->addInstance(guid.as_string(), worldMatrix);
}

ObjectLayer& Object::getLayer() {
    return Application::instance->objectManager.layers[parentLayerName];
}

glm::mat4x4 Object::getAbsoluteMatrix() {
    if (hasParent())
        return parent->getAbsoluteMatrix() * localMatrix;
    else
        return localMatrix;
}

void ObjectLayer::loadHson(IFile* file) {
    auto fileData = file->getFileData();
    hson.parse(fileData.data(), fileData.size());

    std::vector<Object*> needResolveObjects{};
    const std::string name = file->getName();
    for (auto& object : hson.objects) {
        auto& newObject = objects[object.first];
        newObject = std::move(std::make_unique<Object>());
        newObject->create(name, object.first);
        if (object.second.parentID.has_value())
            needResolveObjects.push_back(newObject.get());
    }

    for (auto* object : needResolveObjects)
        object->parent = objects[hson.objects[object->guid].parentID.value()].get();

    for (auto* object : needResolveObjects)
        object->resolve();
}

void ObjectManager::loadHsonSet(IFile* file) {
    layers[file->getName()].loadHson(file);
}

void ObjectManager::loadSets(IDirectory* directory) {
    auto hsons = directory->getFilesByExtension(".hson");
    for (auto& file : hsons)
        loadHsonSet(file.get());
}
