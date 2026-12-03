#include "window.h"
#include <imgui_impl_sdl3.h>

AppWindow* AppWindow::instance = nullptr;

void AppWindow::init(const char* name) {
    if (!SDL_Init(SDL_INIT_VIDEO))
        error("Failed to init SDL video.");

    window = SDL_CreateWindow(name, 1280, 720, SDL_WINDOW_RESIZABLE);
    if (!window)
        error("Failed to init SDL window.");

    instance = this;
}

void AppWindow::poll(void (*func)(SDL_Event e)) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        func(e);
        ImGui_ImplSDL3_ProcessEvent(&e);
    }
}

plume::RenderWindow AppWindow::getNativeWindow() const {
#ifdef WIN32
    SDL_PropertiesID props = SDL_GetWindowProperties(window);
    if (props == 0) {
        error("No SDL window properties were loaded!");
        return nullptr;
    }

    return (plume::RenderWindow)SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
#else
    return window;
#endif
}

AppWindow::~AppWindow() {
    SDL_DestroyWindow(window);
    SDL_Quit();
}
