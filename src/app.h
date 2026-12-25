#pragma once
#include "engine/window.h"
#include "engine/graphics/graphics.h"
#include "engine/camera-manager.h"
#include "engine/imgui-manager.h"
#include "engine/terrain-manager.h"
#include "engine/include-manager.h"
#include "engine/texture-streaming-manager.h"
#include "engine/pac-manager.h"
#include "engine/object-manager.h"
#include "engine/template-manager.h"
#include "engine/primitive-shapes-manager.h"
#include "frame-timer.h"
#include <queue>
#include <functional>

class Application {
public:
    bool isRunning{ true };
    AppWindow window{};
    Graphics graphics{};
    CameraManager cameraManager{};
    ImGuiManager imguiManager{};
    TerrainManager terrainManager{};
    IncludeManager includeManager{};
    TextureStreamingManager textureStreamingManager{};
    PACManager pacManager{};
    ObjectManager objectManager{};
    TemplateManager templateManager{};
    PrimitiveShapesManager primitiveShapesManager{};
    FrameTimer frameTimer{};
    TimeMeasure<> loadTime{};

    std::queue<std::function<void()>> preRenderActions{};

    void init();
    void loop();
    void shutdown();

    inline void enqueueAction(const std::function<void()>& function) {
        preRenderActions.push(function);
    }

    void loadStage(const Template::Config& config, const Template::Config::Stage& stage);

    static Application* instance;
};
