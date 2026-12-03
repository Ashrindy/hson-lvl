#pragma once
#include <SDL3/SDL.h>
#include <plume_render_interface.h>

class AppWindow {
public:
    SDL_Window* window{ nullptr };

    void init(const char* name);
    void poll(void (*func)(SDL_Event e));
    plume::RenderWindow getNativeWindow() const;
    ~AppWindow();

    static AppWindow* instance;
};
