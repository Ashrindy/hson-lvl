#include "frame-timer.h"

void FrameTimer::update() {
    timeMeasure.end();
    timeMeasure.start();
    fpsTimeMeasure.set(1.0f / deltaTime());
}
