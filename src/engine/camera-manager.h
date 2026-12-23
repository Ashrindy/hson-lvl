#pragma once
#include "camera.h"
#include <SDL3/SDL.h>

class CameraManager {
public:
    float cameraSpeed{ 2.5f };
    Camera* mainCamera{ nullptr };
    bool canControl{ false };

    void init(unsigned int width, unsigned int height);
    void resize(unsigned int width, unsigned int height);
    void updateMainCamera();
    void controlMainCamera(SDL_Event& e);
    inline bool canControlCamera() const {
        return (SDL_GetMouseState(NULL, NULL) & SDL_BUTTON_MASK(SDL_BUTTON_RIGHT)) && canControl;
    }
};
