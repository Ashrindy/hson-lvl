#include "app.h"
#include "engine/graphics/pipelines/basic-pipeline.h"
#include "engine/graphics/pipelines/imgui-pipeline.h"
#include <vs.h>
#include <instance_vs.h>
#include <ps.h>
#include <ps_texture.h>
#include "ui/desktop.h"
#include "ui/panels/test-panel.h"
#include "ui/panels/terrain-hierarchy.h"

Application* Application::instance = nullptr;
double Application::loadTime{ 0 };

void Application::init() {
    window.init("hson-lvl");

    cameraManager.init(1280, 720);

    imguiManager.init();
    imguiManager.desktop->addPanel<TestPanel>();
    imguiManager.desktop->addPanel<TerrainHierarchy>();

    graphics.init();
    graphics.addPipeline<BasicPipeline>()->pipelineInfo.camera = cameraManager.mainCamera;
    graphics.addPipeline<ImGuiPipeline>();

    plume::RenderDescriptorRange cbufferDesc{ plume::RenderDescriptorRangeType::CONSTANT_BUFFER, 0, 1 };
    auto* basicShader = graphics.registerShaderResource("basic", {
        .vertexShaderData = vs_shader,
        .vertexShaderSize = sizeof(vs_shader),
        .pixelShaderData = ps_shader,
        .pixelShaderSize = sizeof(ps_shader),
        .descriptorSetDescs = {
            { &cbufferDesc, 1, }
        },
        .pushConstantDescs = {
            { 0, 0, 0, sizeof(glm::mat4x4), plume::RenderShaderStageFlag::VERTEX }
        },
        .mainElements = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT,   0, 0 },
            { "TEXCOORD", 0, 1, plume::RenderFormat::R32G32_FLOAT,      0, 12 }
        }
    });

    auto* instShader = graphics.registerShaderResource("instance", {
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
        .mainElements = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT,   0, 0 },
            { "TEXCOORD", 0, 1, plume::RenderFormat::R32G32_FLOAT,      0, 12 }
        },
        .extraElements = {
            { "MAT41",    0, 2, plume::RenderFormat::R32G32B32A32_FLOAT, 1, 0                  },
            { "MAT42",    0, 3, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 4  },
            { "MAT43",    0, 4, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 8  },
            { "MAT44",    0, 5, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 12 }
        }
    });


    plume::RenderDescriptorRange textureDescriptorDescs[]{ 
        cbufferDesc, 
        { plume::RenderDescriptorRangeType::TEXTURE, 1, 1 },
        { plume::RenderDescriptorRangeType::SAMPLER, 2, 1 }
    };
    graphics.registerShaderResource("texture_basic", {
        .vertexShaderData = vs_shader,
        .vertexShaderSize = sizeof(vs_shader),
        .pixelShaderData = ps_texture_shader,
        .pixelShaderSize = sizeof(ps_texture_shader),
        .descriptorSetDescs = {
            { textureDescriptorDescs, 3 }
        },
        .pushConstantDescs = {
            { 0, 0, 0, sizeof(glm::mat4x4), plume::RenderShaderStageFlag::VERTEX }
        },
        .mainElements = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT,   0, 0 },
            { "TEXCOORD", 0, 1, plume::RenderFormat::R32G32_FLOAT,      0, 12 }
        }
    });

    graphics.registerShaderResource("texture_instance", {
        .vertexShaderData = instance_vs_shader,
        .vertexShaderSize = sizeof(instance_vs_shader),
        .pixelShaderData = ps_texture_shader,
        .pixelShaderSize = sizeof(ps_texture_shader),
        .descriptorSetDescs = {
            { textureDescriptorDescs, 3 }
        },
        .pushConstantDescs = {
        },
        .extraInputSlots = {
            { 1, sizeof(glm::mat4x4), plume::RenderInputSlotClassification::PER_INSTANCE_DATA }
        },
        .mainElements = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT,   0, 0 },
            { "TEXCOORD", 0, 1, plume::RenderFormat::R32G32_FLOAT,      0, 12 }
        },
        .extraElements = {
            { "MAT41",    0, 2, plume::RenderFormat::R32G32B32A32_FLOAT, 1, 0                  },
            { "MAT42",    0, 3, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 4  },
            { "MAT43",    0, 4, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 8  },
            { "MAT44",    0, 5, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 12 }
        }
    });

    instance = this;

	std::chrono::time_point<std::chrono::high_resolution_clock> lastTime{ std::chrono::high_resolution_clock::now() };
    includeManager.registerDirectory("E:\\Steam\\steamapps\\common\\SonicFrontiers\\image\\x64\\raw\\stage\\w6_common.pac");
    textureStreamingManager.registerPackageFolder("E:\\Steam\\steamapps\\common\\SonicFrontiers\\image\\x64\\raw\\texture_streaming");

    terrainManager.init();
    //terrainManager.loadSector("E:\\Steam\\steamapps\\common\\SonicFrontiers\\Mods\\peaktopia\\raw\\stage\\w6d10\\w6d10_trr_s00");
    terrainManager.loadSector("E:\\Steam\\steamapps\\common\\SonicFrontiers\\image\\x64\\raw\\stage\\w6d01\\w6d01_trr_s00.pac");
    terrainManager.loadDensity("E:\\Steam\\steamapps\\common\\SonicFrontiers\\image\\x64\\raw\\stage\\w6d01\\w6d01_trr_density.pac");
    std::chrono::duration<double> loadDelta = std::chrono::high_resolution_clock::now() - lastTime;
    loadTime = loadDelta.count();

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

    /*constexpr int cubePerLine{ 1000 };
    constexpr int cubeAmount{ cubePerLine * cubePerLine };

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
        .shaderResource = instShader
    }, graphics.renderContext);
    graphics.meshResources.push_back(cubeMesh);

    Model* model = new Model{};
    std::vector<ModelInstance> instances{};

    for (auto x = 0; x < cubeAmount; x++) {
        auto& instance = instances.emplace_back();
        instance.worldMatrix = glm::translate(glm::mat4(1), glm::vec3{ (x%cubePerLine)*2, 0, (x/cubePerLine)*2 });
    }

    model->init({
        .meshResources = {
            cubeMesh
        },
        .instances = instances
    }, graphics.renderContext);
    graphics.models.push_back(model);*/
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
                Graphics::instance->resize();
                Application::instance->cameraManager.resize(e.window.data1, e.window.data2);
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
