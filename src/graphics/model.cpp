#include "model.h"
#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/matrix_decompose.hpp>
#include "graphics.h"
#include <algorithm>

using namespace ulvl::gfx;

void Model::updateWorldMatrix() {
	worldMatrix =
		glm::translate(glm::mat4(1), position) *
		glm::toMat4(rotation) *
		glm::scale(glm::mat4(1), scale);
}

Model::Model(ModelDesc desc) : BaseModel{} {
    init(desc);
}

void Model::init(ModelDesc desc) {
    BaseModel::init(desc);
    pipeline.pushConstants[0].setData(&worldMatrix);
    updateWorldMatrix();
}

void Model::shutdown() {
    BaseModel::shutdown();
    meshes.clear();
}
 
void Model::setPosition(const glm::vec3& pos) {
	position = pos;
	updateWorldMatrix();
}

void Model::setRotation(const glm::quat& rot) {
	rotation = rot;
	updateWorldMatrix();
}

void Model::setRotation(const glm::vec3& rot) {
	setRotation(glm::quat(rot));
}

void Model::setScale(const glm::vec3& scale) {
	this->scale = scale;
	updateWorldMatrix();
}

void Model::setWorldMatrix(const glm::mat4& mat) {
    worldMatrix = mat;
    glm::vec3 skew{};
    glm::vec4 perspective{};
    glm::decompose(worldMatrix, scale, rotation, position, skew, perspective);
}

void Model::setModel(app::ModelData* modelData) {
    clearMeshes();

    for (auto& mesh : modelData->meshes)
        addMesh(mesh);
}

void Model::addMesh(app::MeshData& meshData) {
    auto& mainBuffer = pipeline.getMainVertexBuffer();
    auto& vertset = meshData.getVertices(mainBuffer.vertexInfo.vertexLayout);
    addMesh(vertset.vertices, meshData.vertexCount, meshData.indices, meshData.indexCount);
}

void Model::addMesh(void* vertices, unsigned int vcount, unsigned short* indices, unsigned int icount) {
    auto* gfx = Graphics::instance;
    auto& ctx = gfx->renderCtx;

    auto& mainBuffer = pipeline.getMainVertexBuffer();

    int indexOffset = pipeline.indexBuffer.indices.size();
    unsigned int indexC{ icount };
    if (!indices)
        indexC = vcount;
	meshes.emplace_back(indexOffset, indexC);

    unsigned short* inds{ nullptr };
    if (indices) {
        inds = new unsigned short[icount];
        memcpy(inds, indices, sizeof(unsigned short) * icount);
    }

    for (int x = 0; x < icount; x++) {
        inds[x] += mainBuffer.vertexCount;
    }

    pipeline.addVertices(vertices, vcount, 0);
    if (inds) {
        pipeline.addIndices(inds, icount);
        delete[] inds;
    }
}

void Model::clearMeshes() {
    for (auto& mesh : meshes) {
        if (mesh.modelData) {
            auto& meshdata = mesh.modelData->meshes[mesh.meshDataIdx];
            meshdata.dereferenceVertSet(pipeline.getMainVertexBuffer().vertexInfo.vertexLayout);
        }
    }

    meshes.clear();
    pipeline.setVertices(nullptr, 0, 0);
    pipeline.setIndices(nullptr, 0);
}

void Model::render() {
    if (!visible && meshes.size() == 0) return;

    auto* graphics = Graphics::instance;
    auto& ctx = graphics->renderCtx;

    pipeline.render();

    if (pipeline.indexBuffer.buffer)
        for (auto& mesh : meshes)
            ctx.commandList->drawIndexedInstanced(mesh.indexCount, 1, mesh.indexOffset, 0, 0);
    else
        for (auto& mesh : meshes)
            ctx.commandList->drawInstanced(mesh.indexCount, 1, mesh.indexOffset, 0);
}
