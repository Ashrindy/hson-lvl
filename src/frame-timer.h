#pragma once
#include <chrono>

class FrameTimer {
public:
    using clock = std::chrono::high_resolution_clock;
	std::chrono::time_point<clock> lastTime{ clock::now() };
    double deltaTime{ 0 };
    double fps{ 0 };

    void update();
};
