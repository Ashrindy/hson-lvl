#pragma once
#include "engine/window.h"
#include "engine/graphics/graphics.h"

class Application {
public:
    bool isRunning{ true };
    Window window{};
    Graphics graphics{};

    void init();
    void loop();
    void shutdown();

    static Application* instance;
};
