#include "basic-pipeline.h"

struct MainCBuffer {
    glm::mat4x4 viewMat;
    glm::mat4x4 projMat;
};

void BasicPipeline::init(RenderContext& context) {
    plume::RenderBufferDesc cBufferDesc{};
    cBufferDesc.size = sizeof(MainCBuffer);
    cBufferDesc.flags = plume::RenderBufferFlag::CONSTANT;
    cBufferDesc.heapType = plume::RenderHeapType::UPLOAD;
    mainCBuffer = context.device->createBuffer(cBufferDesc);

    pipelineInfo.camera = new Camera{};
    pipelineInfo.camera->setPosition({ 1, 1, -10 });
}

void BasicPipeline::render(RenderContext& context) {
    commandList->clearColor(0, { 0.1f, 0.12f, 0.15f, 1.0f });

    auto* graphics = Graphics::instance;

    if (graphics->models.size() == 0) return;

    MainCBuffer cbuffer{
        .viewMat = pipelineInfo.camera->viewMatrix(),
        .projMat = pipelineInfo.camera->projMatrix()
    };
    void* mappedData = mainCBuffer->map();
    memcpy(mappedData, &cbuffer, sizeof(MainCBuffer));
    mainCBuffer->unmap();

    for (auto* model : graphics->models) {
        if (model->instances.size() == 0) continue;

        commandList->setGraphicsPipelineLayout(model->meshResource->shaderResource->pipelineLayout.get());
        commandList->setPipeline(model->meshResource->pipeline.get());

        if (model->instances.size() > 1) {
            plume::RenderVertexBufferView views[2] {
                model->meshResource->vertexBufferView,
                model->instanceDataBufferView
            };
            commandList->setVertexBuffers(0, views, 2, model->meshResource->shaderResource->inputSlots.data());
        }
        else {
            commandList->setVertexBuffers(0, &model->meshResource->vertexBufferView, 1, model->meshResource->shaderResource->inputSlots.data());

            commandList->setGraphicsPushConstants(0, &model->instances[0]);
        }

        commandList->setIndexBuffer(&model->meshResource->indexBufferView);

        model->meshResource->shaderResource->descriptors[0]->setBuffer(0, mainCBuffer.get());
        commandList->setGraphicsDescriptorSet(model->meshResource->shaderResource->descriptors[0].get(), 0);

        commandList->drawIndexedInstanced(model->meshResource->indexCount, model->instances.size(), 0, 0, 0);
    }
}

void BasicPipeline::shutdown() {
    mainCBuffer.reset();
    delete pipelineInfo.camera;
}
