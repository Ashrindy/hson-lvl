#include "primitive-shapes-manager.h"
#include "../app.h"

static glm::vec3 cubeVertices[] {
    { -0.5f, -0.5f,  0.5f }, {  0.5f, -0.5f,  0.5f },
    {  0.5f,  0.5f,  0.5f }, { -0.5f,  0.5f,  0.5f },
    {  0.5f, -0.5f, -0.5f }, { -0.5f, -0.5f, -0.5f },
    { -0.5f,  0.5f, -0.5f }, {  0.5f,  0.5f, -0.5f },
    { -0.5f, -0.5f, -0.5f }, { -0.5f, -0.5f,  0.5f },
    { -0.5f,  0.5f,  0.5f }, { -0.5f,  0.5f, -0.5f },
    { 0.5f, -0.5f,  0.5f }, { 0.5f, -0.5f, -0.5f },
    { 0.5f,  0.5f, -0.5f }, { 0.5f,  0.5f,  0.5f },
    { -0.5f,  0.5f,  0.5f }, {  0.5f,  0.5f,  0.5f },
    {  0.5f,  0.5f, -0.5f }, { -0.5f,  0.5f, -0.5f },
    { -0.5f, -0.5f, -0.5f }, {  0.5f, -0.5f, -0.5f },
    {  0.5f, -0.5f,  0.5f }, { -0.5f, -0.5f,  0.5f }
};

static unsigned short cubeIndices[]{
    0, 1, 2, 2, 3, 0,
    4, 5, 6, 6, 7, 4,
    8, 9, 10, 10, 11, 8,
    12, 13, 14, 14, 15, 12,
    16, 17, 18, 18, 19, 16,
    20, 21, 22, 22, 23, 20
};

// Taken from https://schneide.blog/2016/07/15/generating-an-icosphere-in-c/
const float X = 0.525731112119133606f;
const float Z = 0.850650808352039932f;
const float N = 0.0f;
 
static glm::vec3 sphereVertices[] {
  { -X, N, Z }, { X, N, Z }, { -X, N, -Z }, { X, N, -Z },
  { N, Z, X }, { N, Z, -X }, { N, -Z, X }, { N, -Z, -X },
  { Z, X, N }, { -Z, X, N }, { Z, -X, N }, { -Z, -X, N }
};
 
static unsigned short sphereIndices[]{
    0, 4, 1, 0, 9, 4, 9, 5, 4, 4, 5, 8, 4, 8, 1,
    8, 10, 1, 8, 3, 10, 5, 3, 8, 5, 2, 3, 2, 7, 3,
    7, 10, 3, 7, 6, 10, 7, 11, 6, 11,0, 6, 0, 1,6,
    6, 1, 10, 9, 0, 11, 9, 11, 2, 9, 2, 5, 7, 2, 11
};

static glm::vec3 cylinderVertices[] {
	{ 0.000000, -0.5, 0.000000 }, { 0.500000, -0.5, 0.000000 },
	{ 0.461940, -0.5, 0.191342 }, { 0.353553, -0.5, 0.353553 },
	{ 0.191342, -0.5, 0.461940 }, { -0.000000, -0.5, 0.500000 },
	{ -0.191342, -0.5, 0.461940 }, { -0.353553, -0.5, 0.353553 },
	{ -0.461940, -0.5, 0.191342 }, { -0.500000, -0.5, -0.000000 },
	{ -0.461940, -0.5, -0.191342 }, { -0.353553, -0.5, -0.353553 },
	{ -0.191342, -0.5, -0.461940 }, { 0.000000, -0.5, -0.500000 },
	{ 0.191342, -0.5, -0.461940 }, { 0.353554, -0.5, -0.353553 },
	{ 0.461940, -0.5, -0.191342 }, { 0.000000, 0.5, 0.000000 },
	{ 0.500000, 0.5, 0.000000 }, { 0.461940, 0.5, 0.191342 },
	{ 0.353553, 0.5, 0.353553 }, { 0.191342, 0.5, 0.461940 },
	{ -0.000000, 0.5, 0.500000 }, { -0.191342, 0.5, 0.461940 },
	{ -0.353553, 0.5, 0.353553 }, { -0.461940, 0.5, 0.191342 },
	{ -0.500000, 0.5, -0.000000 }, { -0.461940, 0.5, -0.191342 },
	{ -0.353553, 0.5, -0.353553 }, { -0.191342, 0.5, -0.461940 },
	{ 0.000000, 0.5, -0.500000 }, { 0.191342, 0.5, -0.461940 },
	{ 0.353554, 0.5, -0.353553 }, { 0.461940, 0.5, -0.191342 }
};

static unsigned short cylinderIndices[] {
	16, 1, 33, 33, 1, 18, 1, 2, 18, 18, 2, 19, 
	2, 3, 19, 19, 3, 20, 3, 4, 20, 20, 4, 21, 
	4, 5, 21, 21, 5, 22, 5, 6, 22, 22, 6, 23, 
	6, 7, 23, 23, 7, 24, 7, 8, 24, 24, 8, 25, 
	8, 9, 25, 25, 9, 26, 9, 10, 26, 26, 10, 27, 
	10, 11, 27, 27, 11, 28, 11, 12, 28, 28, 12, 29, 
	12, 13, 29, 29, 13, 30, 13, 14, 30, 30, 14, 31, 
	14, 15, 31, 31, 15, 32, 15, 16, 32, 32, 16, 33, 
	0, 2, 1, 0, 3, 2, 0, 4, 3, 0, 5, 4, 
	0, 6, 5, 0, 7, 6, 0, 8, 7, 0, 9, 8, 
	0, 10, 9, 0, 11, 10, 0, 12, 11, 0, 13, 12, 
	0, 14, 13, 0, 15, 14, 0, 16, 15, 0, 1, 16, 
	17, 18, 19, 17, 19, 20, 17, 20, 21, 17, 21, 22, 
	17, 22, 23, 17, 23, 24, 17, 24, 25, 17, 25, 26, 
	17, 26, 27, 17, 27, 28, 17, 28, 29, 17, 29, 30, 
	17, 30, 31, 17, 31, 32, 17, 32, 33, 17, 33, 18
};

void PrimitiveShapesManager::init() {
    auto* graphics = Graphics::instance;
    auto* shader = graphics->getShaderResource("instance");

    MeshResource* cubeMesh = graphics->registerMeshResource({
        .lodSets = {
            {
                .vertices = (unsigned char*)cubeVertices,
                .vertexCount = 24,
                .indices = cubeIndices,
                .indexCount = 36,
            }
        },
        .vertexLayout = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT, 0, 0 }
        },
        .vertexStride = 12,
        .shaderResource = shader,
        .enableAlphaBlending = true,
        .enableBackCulling = false
    });

    cubeModel = graphics->registerModel("HLVL_PRIMITIVE_CUBE", {
        .meshResources = { cubeMesh },
        .instanced = true
    });

    MeshResource* sphereMesh = graphics->registerMeshResource({
        .lodSets = {
            {
                .vertices = (unsigned char*)sphereVertices,
                .vertexCount = 12,
                .indices = sphereIndices,
                .indexCount = 60,
            }
        },
        .vertexLayout = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT, 0, 0 }
        },
        .vertexStride = 12,
        .shaderResource = shader,
        .enableAlphaBlending = true,
        .enableBackCulling = false
    });

    sphereModel = graphics->registerModel("HLVL_PRIMITIVE_SPHERE", {
        .meshResources = { sphereMesh },
        .instanced = true
    });

    MeshResource* cylinderMesh = graphics->registerMeshResource({
        .lodSets = {
            {
                .vertices = (unsigned char*)cylinderVertices,
                .vertexCount = 34,
                .indices = cylinderIndices,
                .indexCount = 192,
            }
        },
        .vertexLayout = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT, 0, 0 }
        },
        .vertexStride = 12,
        .shaderResource = shader,
        .enableAlphaBlending = true,
        .enableBackCulling = false
    });

    cylinderModel = graphics->registerModel("HLVL_PRIMITIVE_CYLINDER", {
        .meshResources = { cylinderMesh },
        .instanced = true
    });
}

glm::mat4x4 Primitive::computeFinalMatrix() {
    switch(type) {
    case Primitive::Type::CUBE: return worldMatrix * glm::scale({ 1 }, shapeInfo.cubeInfo.size);
    case Primitive::Type::SPHERE: return worldMatrix * glm::scale({ 1 }, glm::vec3{ shapeInfo.sphereInfo.radius });
    case Primitive::Type::CYLINDER: return worldMatrix * glm::scale({ 1 }, glm::vec3{ shapeInfo.cylinderInfo.radius, shapeInfo.cylinderInfo.height, shapeInfo.cylinderInfo.radius });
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
    case Primitive::Type::CYLINDER: cylinderModel->removeInstance(name); break;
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
    case Primitive::Type::CYLINDER:
        cylinderModel->setWorldMatrix(name, primitive->computeFinalMatrix());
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

Primitive* PrimitiveShapesManager::addCylinder(const std::string& name, const Primitive::CylinderInfo& info, const glm::mat4x4& worldMatrix, const glm::vec4& color) {
    auto* cylinder = addPrimitive(name, worldMatrix, color);
    if (!cylinder) return nullptr;

    cylinder->type = Primitive::Type::CYLINDER;
    cylinder->shapeInfo.cylinderInfo = info;

    cylinderModel->addInstance(name, cylinder->computeFinalMatrix(), color);

    return cylinder;
}

void PrimitiveShapesManager::removeCylinder(const std::string& name) {
    if (!primitives.contains(name)) return;

    auto& primitive = primitives[name];
    if (primitive->type != Primitive::Type::CYLINDER) return;

    primitives.erase(name);
    cylinderModel->removeInstance(name);
}

void PrimitiveShapesManager::setCylinderInfo(const std::string& name, const Primitive::CylinderInfo& info) {
    if (!primitives.contains(name)) return;

    auto& primitive = primitives[name];
    if (primitive->type != Primitive::Type::CYLINDER) return;

    primitive->shapeInfo.cylinderInfo = info;
    cylinderModel->setWorldMatrix(name, primitive->computeFinalMatrix());
}
