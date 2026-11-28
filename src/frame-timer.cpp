#include "frame-timer.h"

void FrameTimer::update() {
    auto now = clock::now();
    std::chrono::duration<float> delta = now - lastTime;
    deltaTime = delta.count();
    fps = 1.0f / deltaTime;
    lastTime = now;
}
