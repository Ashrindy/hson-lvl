#include "primitive-shapes-manager.h"
#include "../app.h"

static glm::vec3 cubeVertices[] {
    { -0.5f, -0.5f,  0.5f },
    {  0.5f, -0.5f,  0.5f },
    {  0.5f,  0.5f,  0.5f },
    { -0.5f,  0.5f,  0.5f },

    {  0.5f, -0.5f, -0.5f },
    { -0.5f, -0.5f, -0.5f },
    { -0.5f,  0.5f, -0.5f },
    {  0.5f,  0.5f, -0.5f },

    { -0.5f, -0.5f, -0.5f },
    { -0.5f, -0.5f,  0.5f },
    { -0.5f,  0.5f,  0.5f },
    { -0.5f,  0.5f, -0.5f },

    { 0.5f, -0.5f,  0.5f },
    { 0.5f, -0.5f, -0.5f },
    { 0.5f,  0.5f, -0.5f },
    { 0.5f,  0.5f,  0.5f },

    { -0.5f,  0.5f,  0.5f },
    {  0.5f,  0.5f,  0.5f },
    {  0.5f,  0.5f, -0.5f },
    { -0.5f,  0.5f, -0.5f },

    { -0.5f, -0.5f, -0.5f },
    {  0.5f, -0.5f, -0.5f },
    {  0.5f, -0.5f,  0.5f },
    { -0.5f, -0.5f,  0.5f }
};

static unsigned short cubeIndices[]{
    0, 1, 2, 2, 3, 0,
    4, 5, 6, 6, 7, 4,
    8, 9, 10,10,11,8,
    12,13,14,14,15,12,
    16,17,18,18,19,16,
    20,21,22,22,23,20
};

void PrimitiveShapesManager::init() {
    auto* graphics = Graphics::instance;
    auto* shader = graphics->getShaderResource("instance");

    MeshResource* cubeMesh = graphics->registerMeshResource({
        .vertices = (unsigned char*)cubeVertices,
        .vertexCount = 24,
        .vertexLayout = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT, 0, 0 }
        },
        .vertexStride = 12,
        .indices = cubeIndices,
        .indexCount = 36,
        .shaderResource = shader,
        .enableAlphaBlending = true,
        .enableBackCulling = false
    });

    cubeModel = graphics->registerModel("HLVL_PRIMITIVE_CUBE", {
        .meshResources = { cubeMesh },
        .instanced = true
    });
}

glm::mat4x4 Primitive::computeFinalMatrix() {
    switch(type) {
    case Primitive::Type::CUBE: return worldMatrix * glm::scale({ 1 }, shapeInfo.cubeInfo.size);
    };
    return worldMatrix;
}

Primitive* PrimitiveShapesManager::addPrimitive(const std::string& name, const glm::mat4x4& worldMatrix, const glm::vec4& color) {
    if (primitives.contains(name)) return nullptr;

    auto& primitive = primitives[name];
    primitive = std::move(std::make_unique<Primitive>());
    primitive->worldMatrix = worldMatrix;
    primitive->color = color;

    return primitive.get();
}

void PrimitiveShapesManager::setWorldMatrix(const std::string& name, const glm::mat4x4& worldMatrix) {
    if (!primitives.contains(name)) return;

    auto& primitive = primitives[name];
    primitive->worldMatrix = worldMatrix;
    switch (primitive->type) {
    case Primitive::Type::CUBE:
        cubeModel->setWorldMatrix(name, primitive->computeFinalMatrix());
        break;
    }
}

Primitive* PrimitiveShapesManager::addCube(const std::string& name, const Primitive::CubeInfo& info, const glm::mat4x4& worldMatrix, const glm::vec4& color) {
    auto* cube = addPrimitive(name, worldMatrix, color);
    if (!cube) return nullptr;

    cube->type = Primitive::Type::CUBE;
    cube->shapeInfo.cubeInfo = info;

    cubeModel->addInstance(name, cube->computeFinalMatrix(), color);

    return cube;
}

void PrimitiveShapesManager::removeCube(const std::string& name) {
    if (!primitives.contains(name)) return;

    primitives.erase(name);
    cubeModel->removeInstance(name);
}

