#pragma once
#include "engine/window.h"
#include "engine/graphics/graphics.h"
#include "engine/camera-manager.h"
#include "frame-timer.h"

class Application {
public:
    bool isRunning{ true };
    Window window{};
    Graphics graphics{};
    CameraManager cameraManager{};
    FrameTimer frameTimer{};

    void init();
    void loop();
    void shutdown();

    static Application* instance;
};
