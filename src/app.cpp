#include "app.h"
#include "shaders.h"
#include "engine/graphics/pipelines/basic-pipeline.h"
#include "engine/graphics/pipelines/imgui-pipeline.h"
#include "ui/desktop.h"
#include "ui/panels/test-panel.h"
#include "ui/panels/profiler-view.h"
#include "ui/panels/terrain-hierarchy.h"
#include "ui/panels/log-view.h"
#include "ui/operation-modes/object-editor/object-editor.h"
#include "ui/panels/viewport.h"

Application* Application::instance = nullptr;
//double Application::loadTime{ 0 };

void Application::init() {
    instance = this;

    window.init("hson-lvl");

    cameraManager.init(1280, 720);

    imguiManager.init();
    imguiManager.desktop->addPanel<TestPanel>();
    imguiManager.desktop->addPanel<TerrainHierarchy>();
    imguiManager.desktop->addPanel<LogView>();
    imguiManager.desktop->addPanel<ProfilerView>();
    imguiManager.desktop->setOpMode<ObjectEditor>();
    imguiManager.desktop->addPanel<Viewport>();

    graphics.init();
    //auto* basicPipeline = graphics.addPipeline<BasicPipeline>();
    //basicPipeline->pipelineInfo.camera = Application::instance->cameraManager.mainCamera;
    imguiManager.imguiPipeline = graphics.addPipeline<ImGuiPipeline>();
    //imguiManager.imguiPipeline->basicPipeline = basicPipeline;

    registerShaders(graphics);

    primitiveShapesManager.init();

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
    
    MeshResource* cubeMesh = graphics.registerMeshResource({
        .lodSets = {
            {
                .vertices = (unsigned char*)vertices,
                .vertexCount = 24,
                .indices = cubeIndices,
                .indexCount = 36
            }
        },
        .vertexLayout = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT, 0, 0 }
        },
        .vertexStride = 12,
        .shaderResource = graphics.getShaderResource("instance")
    });

    graphics.registerModel("HLVL_CUBE", {
        .meshResources = { { cubeMesh } },
        .instanced = true
    });

    templateManager.init();
    templateManager.setTemplate("rangers");

    includeManager.registerDirectory("res");

    terrainManager.init();
}

void Application::loop() {
    while (isRunning) {
        while (preRenderActions.size() > 0) {
            auto& action = preRenderActions.front();
            action();
            preRenderActions.pop();
        }

        frameTimer.update();

        window.poll([](SDL_Event e) {
            switch(e.type) {
            case SDL_EVENT_QUIT: 
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                Application::instance->isRunning = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                if (e.window.data1 == 0 || e.window.data2 == 0)
                    break;
                //Application::instance->cameraManager.resize(e.window.data1, e.window.data2);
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
