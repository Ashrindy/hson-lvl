#include "camera-manager.h"
#include "../app.h"

void CameraManager::init(unsigned int width, unsigned int height) {
    mainCamera = new Camera{ width, height };
}

void CameraManager::resize(unsigned int width, unsigned int height) {
    mainCamera->setAspectRatio((float)width/(float)height);
}

void CameraManager::updateMainCamera() {
    auto* window = Application::instance->window.window;
    SDL_SetWindowRelativeMouseMode(window, canControlCamera());
    if (!canControlCamera()) return;

    const float speed = cameraSpeed * Application::instance->frameTimer.deltaTime();

    const bool* keys = SDL_GetKeyboardState(NULL);

    if (keys[SDL_SCANCODE_W]) mainCamera->addPosition(speed * mainCamera->front());
    if (keys[SDL_SCANCODE_S]) mainCamera->addPosition(speed * -mainCamera->front());
    if (keys[SDL_SCANCODE_D]) mainCamera->addPosition(speed * mainCamera->right());
    if (keys[SDL_SCANCODE_A]) mainCamera->addPosition(speed * -mainCamera->right());
    if (keys[SDL_SCANCODE_SPACE]) mainCamera->addPosition(speed * glm::vec3{ 0, 1, 0 });
    if (keys[SDL_SCANCODE_LCTRL]) mainCamera->addPosition(speed * glm::vec3{ 0, -1, 0 });
}

void CameraManager::controlMainCamera(SDL_Event& e) {
    if (!canControlCamera()) return;
    auto* window = Application::instance->window.window;

    switch (e.type) {
        case SDL_EVENT_MOUSE_MOTION: {
            float xoffset = (float)e.motion.xrel;
            float yoffset = (float)-e.motion.yrel;

            const float sensitivity = 0.01f;
            mainCamera->addRotation(glm::vec3{
                yoffset * sensitivity,
                xoffset * sensitivity,
                0.0f
            });

            float mouseX, mouseY;
            SDL_GetMouseState(&mouseX, &mouseY);
            mouseX -= xoffset;
            mouseY += yoffset;
            SDL_WarpMouseInWindow(window, mouseX, mouseY);

            break;
        }

        case SDL_EVENT_MOUSE_WHEEL: {
            cameraSpeed += (float)e.wheel.y * 3;
            cameraSpeed = std::clamp(cameraSpeed, 1.0f, 900.0f);
            break;
        }
    }
}
