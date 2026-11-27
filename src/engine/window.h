#pragma once
#include <SDL3/SDL.h>

class Window {
public:
    SDL_Window* window{ nullptr };

    void init(const char* name);
    void poll(void (*func)(SDL_Event e));
    void* getNativeWindow() const;
    ~Window();

    static Window* instance;
};
