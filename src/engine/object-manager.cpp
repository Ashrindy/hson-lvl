#include "object-manager.h"
#include "../app.h"
#include "../io/hedgelib-helpers.h"
#include <hedgelib/hl_math.h>
#include "../io/mirage-model.h"
#include <glm/gtx/matrix_decompose.hpp>

void Object::create(const std::string& layerName, const hl::guid& guid) {
    this->guid = guid;
    parentLayerName = layerName;

    auto& objectLayer = getLayer();
    auto& hsonObject = objectLayer.hson.objects[guid];

    auto* app = Application::instance;
    auto& templateManager = app->templateManager;
    if (templateManager.containsObjectType(hsonObject.type)) {
        templateManager.initializeObject(hsonObject.type, this);
    }
    else {
        auto& visual = visualModels["BASE"];
        visual.model = app->graphics.getModel("HLVL_CUBE");
        visual.instanceName = guid.as_string() + "BASE";
    }
    updateLocalMatrix();

    if (!hsonObject.parentID.has_value())
        resolve();
}

void Object::resolve() {
    updateWorldMatrix();
    for (const auto& [name, visual] : visualModels)
        visual.model->addInstance(visual.instanceName, worldMatrix * visual.modelOffsetMatrix * modelOffsetMatrix, visual.color);
    auto& primitiveManager = Application::instance->primitiveShapesManager;
    for (const auto& [name, primitive] : visualPrimitives)
        primitiveManager.setWorldMatrix(primitive.instanceName, worldMatrix * primitive.offsetMatrix);
    resolved = true;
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

void Object::updateLocalMatrix() {
    auto& hsonObject = getLayer().hson.objects[guid];
    localMatrix = glm::translate({ 1 }, CONV_HL_MATH(glm::vec3, hsonObject.position.value()));
    glm::quat rotation{ 1, 0, 0, 0, };
    if (hsonObject.rotation.has_value()) {
        auto ogQuat = hsonObject.rotation.value();
        rotation = glm::quat{ ogQuat.w, ogQuat.x, ogQuat.y, ogQuat.z };
    }
    localMatrix *= glm::toMat4(rotation) * glm::scale({ 1 }, glm::vec3{ 1, 1, 1 });
	glm::mat4x4 flipZ{ 1 };
	flipZ[2][2] = -1;
	localMatrix = flipZ * localMatrix * flipZ;
}

void Object::updateModelInstances() {
    for (const auto& [name, visual] : visualModels)
        visual.model->setWorldMatrix(visual.instanceName, worldMatrix * visual.modelOffsetMatrix * modelOffsetMatrix);
    auto& primitiveManager = Application::instance->primitiveShapesManager;
    for (const auto& [name, primitive] : visualPrimitives)
        primitiveManager.setWorldMatrix(primitive.instanceName, worldMatrix * primitive.offsetMatrix);
}

void Object::setPosition(const glm::vec3& position) {
    auto& hsonObject = getLayer().hson.objects[guid];
    hl::vec3 hlPos{ position.x, position.y, position.z };
    hsonObject.position = hlPos;
    updateLocalMatrix();
    updateWorldMatrix();
    updateModelInstances();
}

void Object::setRotation(const glm::quat& rotation) {
    auto& hsonObject = getLayer().hson.objects[guid];
    hl::quat hlRot{ rotation.x, rotation.y, rotation.z, rotation.w };
    hsonObject.rotation = hlRot;
    updateLocalMatrix();
    updateWorldMatrix();
    updateModelInstances();
}

void Object::setWorldMatrix(const glm::mat4& worldMatrix) {
    glm::vec3 position;
    glm::quat rotation;
    glm::vec3 scale, skew;
    glm::vec4 perspective;

    auto worldMat = worldMatrix;
    glm::mat4x4 flipZ{ 1 };
	flipZ[2][2] = -1;
	worldMat = flipZ * worldMat * flipZ;

    if (glm::decompose(worldMat, scale, rotation, position, skew, perspective)) {
        auto& hsonObject = getLayer().hson.objects[guid];
        hl::vec3 hlPos{ position.x, position.y, position.z };
        hsonObject.position = hlPos;
        hl::quat hlRot{ rotation.x, rotation.y, rotation.z, rotation.w };
        hsonObject.rotation = hlRot;

        updateLocalMatrix();
        updateWorldMatrix();
        updateModelInstances();
    }
}

glm::mat4 Object::getWorldMatrix() const {
    return worldMatrix;
}

void Object::addVisual(const std::string& name, const std::string& modelName, const glm::mat4x4& offsetMatrix, const glm::vec4& color) {
    if (visualModels.contains(name)) return;

    auto& hsonObject = getHsonObject();

    auto* app = Application::instance;
    auto& visual = visualModels[name];
    if (modelName != "") {
        auto* model = createMirageModel(modelName, [](std::unordered_map<std::string, ModelInstance>& instances, Model* model){}, true);
        if (!model) {
            WARNING_LOG("Failed to load model for '%s', defaulting to cube.", hsonObject.type.c_str());
            visual.model = app->graphics.getModel("HLVL_CUBE");
        }
        else {
            visual.model = model;
        }
    }
    else
        visual.model = app->graphics.getModel("HLVL_CUBE");
    
    visual.instanceName = guid.as_string() + name;
    visual.modelOffsetMatrix = offsetMatrix;
    visual.color = color;

    if (resolved) {
        visual.model->addInstance(visual.instanceName, worldMatrix * visual.modelOffsetMatrix * modelOffsetMatrix, color);
    }
}

void Object::setVisualModel(const std::string& name, const std::string& modelName) {
    if (!visualModels.contains(name)) return;

    auto& visual = visualModels[name];
    visual.model->removeInstance(visual.instanceName);

    auto* app = Application::instance;
    auto& hsonObject = getHsonObject();
    if (modelName != "") {
        auto* model = createMirageModel(modelName, [](std::unordered_map<std::string, ModelInstance>& instances, Model* model){}, true);
        if (!model) {
            WARNING_LOG("Failed to load model for '%s', defaulting to cube.", hsonObject.type.c_str());
            visual.model = app->graphics.getModel("HLVL_CUBE");
        }
        else {
            visual.model = model;
        }
    }
    else
        visual.model = app->graphics.getModel("HLVL_CUBE");

    visual.model->addInstance(visual.instanceName, worldMatrix * visual.modelOffsetMatrix * modelOffsetMatrix);
}

void Object::setVisualMatrix(const std::string& name, const glm::mat4x4& offsetMatrix) {
    if (!visualModels.contains(name)) return;

    auto& visual = visualModels[name];
    visual.modelOffsetMatrix = offsetMatrix;
    visual.model->setWorldMatrix(visual.instanceName, worldMatrix * offsetMatrix * modelOffsetMatrix);
}

void Object::setVisualColor(const std::string& name, const glm::vec4& color) {
    if (!visualModels.contains(name)) return;

    auto& visual = visualModels[name];
    visual.model->setColor(visual.instanceName, color);
}

void Object::removeVisual(const std::string& name) {
    if (!visualModels.contains(name)) return;

    auto& visual = visualModels[name];
    visual.model->removeInstance(visual.instanceName);
    visualModels.erase(name);
}

void Object::clearVisuals() {
    for (const auto& [name, visual] : visualModels)
        visual.model->removeInstance(visual.instanceName);
    visualModels.clear();
}

void Object::addPrimitiveCube(const std::string& name, const Primitive::CubeInfo& cubeInfo, const glm::vec4& color, const glm::mat4x4& offsetMatrix) {
    if (visualPrimitives.contains(name)) return;

    auto* app = Application::instance;
    auto& primitive = visualPrimitives[name];
    primitive.offsetMatrix = offsetMatrix;
    primitive.instanceName = guid.as_string() + name;
    primitive.primitive = app->primitiveShapesManager.addCube(primitive.instanceName, cubeInfo, worldMatrix * offsetMatrix, color);
}

void Object::setPrimitiveCubeInfo(const std::string& name, const Primitive::CubeInfo& cubeInfo) {
    if (!visualPrimitives.contains(name)) return;

    auto* app = Application::instance;
    auto& primitive = visualPrimitives[name];
    app->primitiveShapesManager.setCubeInfo(primitive.instanceName, cubeInfo);
}

void Object::addPrimitiveSphere(const std::string& name, const Primitive::SphereInfo& sphereInfo, const glm::vec4& color, const glm::mat4x4& offsetMatrix) {
    if (visualPrimitives.contains(name)) return;

    auto* app = Application::instance;
    auto& primitive = visualPrimitives[name];
    primitive.offsetMatrix = offsetMatrix;
    primitive.instanceName = guid.as_string() + name;
    primitive.primitive = app->primitiveShapesManager.addSphere(primitive.instanceName, sphereInfo, worldMatrix * offsetMatrix, color);
}

void Object::setPrimitiveSphereInfo(const std::string& name, const Primitive::SphereInfo& sphereInfo) {
    if (!visualPrimitives.contains(name)) return;

    auto* app = Application::instance;
    auto& primitive = visualPrimitives[name];
    app->primitiveShapesManager.setSphereInfo(primitive.instanceName, sphereInfo);
}

void Object::addPrimitiveCylinder(const std::string& name, const Primitive::CylinderInfo& cylinderInfo, const glm::vec4& color, const glm::mat4x4& offsetMatrix) {
    if (visualPrimitives.contains(name)) return;

    auto* app = Application::instance;
    auto& primitive = visualPrimitives[name];
    primitive.offsetMatrix = offsetMatrix;
    primitive.instanceName = guid.as_string() + name;
    primitive.primitive = app->primitiveShapesManager.addCylinder(primitive.instanceName, cylinderInfo, worldMatrix * offsetMatrix, color);
}

void Object::setPrimitiveCylinderInfo(const std::string& name, const Primitive::CylinderInfo& cylinderInfo) {
    if (!visualPrimitives.contains(name)) return;

    auto* app = Application::instance;
    auto& primitive = visualPrimitives[name];
    app->primitiveShapesManager.setCylinderInfo(primitive.instanceName, cylinderInfo);
}

void Object::removePrimitive(const std::string& name) {
    if (!visualPrimitives.contains(name)) return;

    auto* app = Application::instance;
    auto& primitive = visualPrimitives[name];
    app->primitiveShapesManager.removePrimitive(primitive.instanceName);
    visualPrimitives.erase(name);
};

Primitive::Type Object::getPrimitiveType(const std::string& name) {
    if (!visualPrimitives.contains(name)) return Primitive::Type::CUBE;

    return visualPrimitives[name].primitive->type;
}

static const glm::vec4 defaultColor{ 1 };
const glm::vec4& Object::getPrimitiveColor(const std::string& name) {
    if (!visualPrimitives.contains(name)) return defaultColor;

    return visualPrimitives[name].primitive->color;
}

void Object::setPrimitiveMatrix(const std::string& name, const glm::mat4x4& offsetMatrix) {
    if (!visualPrimitives.contains(name)) return;

    auto* app = Application::instance;
    auto& primitive = visualPrimitives[name];
    primitive.offsetMatrix = offsetMatrix;
    app->primitiveShapesManager.setWorldMatrix(primitive.instanceName, worldMatrix * offsetMatrix);
}

hl::hson::object& Object::getHsonObject() {
    return getLayer().hson.objects[guid];
}

void ObjectLayer::loadHson(const std::string& name, hl::hson::project& hson) {
    loadTime.start();
    this->hson = hson;
    auto* app = Application::instance;
    auto& objectManager = app->objectManager;
    auto& templateManager = app->templateManager;
    auto& includeManager = app->includeManager;
    std::vector<Object*> needResolveObjects{};
    std::unordered_set<std::string> objectTypes{};
    for (auto& object : hson.objects) {
        auto objectType = object.second.type;
        if (!objectTypes.contains(objectType)) {
            auto dependencies = templateManager.getDependencies(objectType);
            if (dependencies.size() > 0) {
                auto gameFolder = templateManager.getGameFolder();
                for (auto& dependency : dependencies)
                    includeManager.registerDirectory(gameFolder / dependency);
            }
            objectTypes.insert(objectType);
        }

        auto& newObject = objects[object.first];
        newObject = std::move(std::make_unique<Object>());
        newObject->create(name, object.first);
        objectsByType[object.second.type].push_back(newObject.get());
        objectManager.objects[object.first] = newObject.get();
        objectManager.objectsByType[object.second.type].push_back(newObject.get());
        if (object.second.parentID.has_value())
            needResolveObjects.push_back(newObject.get());
    }

    for (auto* object : needResolveObjects)
        object->parent = objects[hson.objects[object->guid].parentID.value()].get();

    for (auto* object : needResolveObjects)
        object->resolve();
    loadTime.end();
}

void ObjectLayer::loadGedit(IFile* file) {
    auto& templateManager = Application::instance->templateManager;

    fileParseTime.start();
    filepath = file->getFullPath();
    auto fileData = file->getFileData();
    const auto rawWorld = hl::bina::fix64<hl::hh::gedit::v3::raw_world>(fileData.data(), fileData.size());

    hl::hson::project hsonProject;
    rawWorld->add_to_hson(hsonProject, &templateManager.selectedTemplate->hsonTemplate, true);
    fileParseTime.end();
    loadHson(file->getName(), hsonProject);
}

void ObjectManager::loadHsonSet(IFile* file) {
    layers[file->getName()].loadHson(file);
    INFO_LOG("(ObjectManager) Successfully loaded set '%s'", file->getFullPath().string().c_str());
}

void ObjectManager::loadGeditSet(IFile* file) {
    layers[file->getName()].loadGedit(file);
    INFO_LOG("(ObjectManager) Successfully loaded set '%s'", file->getFullPath().string().c_str());
}

std::vector<std::string> ObjectManager::loadSets(IDirectory* directory) {
    loadTime.start();

    std::vector<std::string> loadedLayer{};
    auto hsons = directory->getFilesByExtension(".hson");
    for (auto& file : hsons) {
        loadHsonSet(file.get());
        loadedLayer.emplace_back(file->getName());
    }

    auto gedits = directory->getFilesByExtension(".gedit");
    for (auto& file : gedits) {
        loadGeditSet(file.get());
        loadedLayer.emplace_back(file->getName());
    }

    loadTime.end();

    return loadedLayer;
}
