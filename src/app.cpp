#include "app.h"
#include "engine/graphics/pipelines/basic-pipeline.h"
#include "engine/graphics/pipelines/imgui-pipeline.h"
#include "engine/graphics/shaders/vs.h"
#include "engine/graphics/shaders/instance_vs.h"
#include "engine/graphics/shaders/ps.h"
#include "ui/desktop.h"
#include "ui/panels/test-panel.h"

Application* Application::instance = nullptr;

void Application::init() {
    window.init("hson-lvl");

    cameraManager.init(1280, 720);

    imguiManager.init();
    imguiManager.desktop->addPanel<TestPanel>();

    graphics.init();
    graphics.addPipeline<BasicPipeline>()->pipelineInfo.camera = cameraManager.mainCamera;
    graphics.addPipeline<ImGuiPipeline>();

    plume::RenderDescriptorRange cbufferDesc{ plume::RenderDescriptorRangeType::CONSTANT_BUFFER, 0, 1 };
    ShaderResource* basicShader = new ShaderResource{};
    basicShader->init({
        .vertexShaderData = vs_shader,
        .vertexShaderSize = sizeof(vs_shader),
        .pixelShaderData = ps_shader,
        .pixelShaderSize = sizeof(ps_shader),
        .descriptorSetDescs = {
            { &cbufferDesc, 1, }
        },
        .pushConstantDescs = {
            { 0, 0, 0, sizeof(glm::mat4x4), plume::RenderShaderStageFlag::VERTEX }
        }
    }, graphics.renderContext);
    graphics.shaderResources.push_back(basicShader);

    ShaderResource* instBasicShader = new ShaderResource{};
    instBasicShader->init({
        .vertexShaderData = instance_vs_shader,
        .vertexShaderSize = sizeof(instance_vs_shader),
        .pixelShaderData = ps_shader,
        .pixelShaderSize = sizeof(ps_shader),
        .descriptorSetDescs = {
            { &cbufferDesc, 1, }
        },
        .pushConstantDescs = {
        },
        .extraInputSlots = {
            { 1, sizeof(glm::mat4x4), plume::RenderInputSlotClassification::PER_INSTANCE_DATA }
        },
        .extraElements = {
            { "MAT41",    0, 1, plume::RenderFormat::R32G32B32A32_FLOAT, 1, 0                  },
            { "MAT42",    0, 2, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 4  },
            { "MAT43",    0, 3, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 8  },
            { "MAT44",    0, 4, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 12 }
        }
    }, graphics.renderContext);
    graphics.shaderResources.push_back(instBasicShader);

    terrainManager.init();
    terrainManager.load("E:\\Steam\\steamapps\\common\\SonicFrontiers\\Mods\\minecraftsonic\\raw\\stage\\w6d10\\w6d10_trr_s00\\main.pcmodel");

    glm::vec3 vertices[] {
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

    unsigned short cubeIndices[]{
        0, 1, 2, 2, 3, 0,
        4, 5, 6, 6, 7, 4,
        8, 9, 10,10,11,8,
        12,13,14,14,15,12,
        16,17,18,18,19,16,
        20,21,22,22,23,20
    };

    MeshResource* cubeMesh = new MeshResource{};
    cubeMesh->init({
        .vertices = (unsigned char*)vertices,
        .vertexCount = 24,
        .vertexLayout = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT, 0, 0 }
        },
        .vertexStride = 12,
        .indices = cubeIndices,
        .indexCount = 36,
        .shaderResource = basicShader
    }, graphics.renderContext);
    graphics.meshResources.push_back(cubeMesh);

    Model* model = new Model{};
    model->meshResource = cubeMesh;
    auto& inst = model->instances.emplace_back();
    inst.worldMatrix = glm::mat4x4{ 1 };
    graphics.models.push_back(model);

    instance = this;
}

void Application::loop() {
    while (isRunning) {
        frameTimer.update();

        window.poll([](SDL_Event e) {
            switch(e.type) {
            case SDL_EVENT_QUIT: 
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                Application::instance->isRunning = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                Graphics::instance->resize();
                break;
            }
            Application::instance->cameraManager.controlMainCamera(e);
        });

        cameraManager.updateMainCamera();

        graphics.render();
    }
}

void Application::shutdown() {
    graphics.shutdown();
}
