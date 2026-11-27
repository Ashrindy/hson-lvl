#include "app.h"
#include "engine/graphics/pipelines/imgui-pipeline.h"

Application* Application::instance = nullptr;

void Application::init() {
    window.init("hson-lvl");
    graphics.init();
    graphics.addPipeline<ImGuiPipeline>();

    instance = this;
}

void Application::loop() {
    while (isRunning) {
        window.poll([](SDL_Event e) {
            switch(e.type) {
            case SDL_EVENT_QUIT: 
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                Application::instance->isRunning = false;
                break;
            }
        });

        graphics.render();
    }
}

void Application::shutdown() {
    graphics.shutdown();
}
