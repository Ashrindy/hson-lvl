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

const float X = 0.525731112119133606f;
const float Z = 0.850650808352039932f;
const float N = 0.0f;
 
static glm::vec3 sphereVertices[] {
  {-X,N,Z}, {X,N,Z}, {-X,N,-Z}, {X,N,-Z},
  {N,Z,X}, {N,Z,-X}, {N,-Z,X}, {N,-Z,-X},
  {Z,X,N}, {-Z,X, N}, {Z,-X,N}, {-Z,-X, N}
};
 
static unsigned short sphereIndices[]{
  0,4,1, 0,9,4, 9,5,4, 4,5,8, 4,8,1,
  8,10,1,8,3,10,5,3,8, 5,2,3, 2,7,3,
  7,10,3,7,6,10,7,11,6,11,0,6,0,1,6,
  6,1,10,9,0,11,9,11,2,9,2,5, 7,2,11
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

    // TODO: Smooth out the icosahedron, so that it's an actual icosphere
    MeshResource* sphereMesh = graphics->registerMeshResource({
        .vertices = (unsigned char*)sphereVertices,
        .vertexCount = 12,
        .vertexLayout = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT, 0, 0 }
        },
        .vertexStride = 12,
        .indices = sphereIndices,
        .indexCount = 60,
        .shaderResource = shader,
        .enableAlphaBlending = true,
        .enableBackCulling = false
    });

    sphereModel = graphics->registerModel("HLVL_PRIMITIVE_SPHERE", {
        .meshResources = { sphereMesh },
        .instanced = true
    });
}

glm::mat4x4 Primitive::computeFinalMatrix() {
    switch(type) {
    case Primitive::Type::CUBE: return worldMatrix * glm::scale({ 1 }, shapeInfo.cubeInfo.size);
    case Primitive::Type::SPHERE: return worldMatrix * glm::scale({ 1 }, glm::vec3{ shapeInfo.sphereInfo.radius });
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

void PrimitiveShapesManager::removePrimitive(const std::string& name) {
    if (!primitives.contains(name)) return;

    auto& primitive = primitives[name];
    switch(primitive->type) {
    case Primitive::Type::CUBE: cubeModel->removeInstance(name); break;
    case Primitive::Type::SPHERE: sphereModel->removeInstance(name); break;
    };
    primitives.erase(name);
}

void PrimitiveShapesManager::setWorldMatrix(const std::string& name, const glm::mat4x4& worldMatrix) {
    if (!primitives.contains(name)) return;

    auto& primitive = primitives[name];
    primitive->worldMatrix = worldMatrix;
    switch (primitive->type) {
    case Primitive::Type::CUBE:
        cubeModel->setWorldMatrix(name, primitive->computeFinalMatrix());
        break;
    case Primitive::Type::SPHERE:
        sphereModel->setWorldMatrix(name, primitive->computeFinalMatrix());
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

    auto& primitive = primitives[name];
    if (primitive->type != Primitive::Type::CUBE) return;

    primitives.erase(name);
    cubeModel->removeInstance(name);
}

void PrimitiveShapesManager::setCubeInfo(const std::string& name, const Primitive::CubeInfo& info) {
    if (!primitives.contains(name)) return;

    auto& primitive = primitives[name];
    if (primitive->type != Primitive::Type::CUBE) return;

    primitive->shapeInfo.cubeInfo = info;
    cubeModel->setWorldMatrix(name, primitive->computeFinalMatrix());
}

Primitive* PrimitiveShapesManager::addSphere(const std::string& name, const Primitive::SphereInfo& info, const glm::mat4x4& worldMatrix, const glm::vec4& color) {
    auto* sphere = addPrimitive(name, worldMatrix, color);
    if (!sphere) return nullptr;

    sphere->type = Primitive::Type::SPHERE;
    sphere->shapeInfo.sphereInfo = info;

    sphereModel->addInstance(name, sphere->computeFinalMatrix(), color);

    return sphere;
}

void PrimitiveShapesManager::removeSphere(const std::string& name) {
    if (!primitives.contains(name)) return;

    auto& primitive = primitives[name];
    if (primitive->type != Primitive::Type::SPHERE) return;

    primitives.erase(name);
    sphereModel->removeInstance(name);
}

void PrimitiveShapesManager::setSphereInfo(const std::string& name, const Primitive::SphereInfo& info) {
    if (!primitives.contains(name)) return;

    auto& primitive = primitives[name];
    if (primitive->type != Primitive::Type::SPHERE) return;

    primitive->shapeInfo.sphereInfo = info;
    sphereModel->setWorldMatrix(name, primitive->computeFinalMatrix());
}
