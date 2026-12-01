#pragma once
#include "engine/window.h"
#include "engine/graphics/graphics.h"
#include "engine/camera-manager.h"
#include "engine/imgui-manager.h"
#include "engine/terrain-manager.h"
#include "engine/include-manager.h"
#include "engine/texture-streaming-manager.h"
#include "frame-timer.h"

class Application {
public:
    bool isRunning{ true };
    Window window{};
    Graphics graphics{};
    CameraManager cameraManager{};
    ImGuiManager imguiManager{};
    TerrainManager terrainManager{};
    IncludeManager includeManager{};
    TextureStreamingManager textureStreamingManager{};
    FrameTimer frameTimer{};

    void init();
    void loop();
    void shutdown();

    static Application* instance;
};
