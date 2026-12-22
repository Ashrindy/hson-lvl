#pragma once
#include <numeric>

// Inspired by/Taken from UnleashedRecomp

#define PROFILER_VALUE_COUNT 256

template<typename UNIT = std::ratio<1, 1>>
struct TimeMeasure {
    double time{ 0 };
    double values[PROFILER_VALUE_COUNT]{};
    std::chrono::time_point<std::chrono::high_resolution_clock> lastTime{};

    inline void start() {
        lastTime = std::chrono::high_resolution_clock::now();
    }
    inline void end() {
        std::chrono::duration<double, UNIT> loadDelta = std::chrono::high_resolution_clock::now() - lastTime;
        time = loadDelta.count();
    }
    inline void set(double v) {
        time = v;
    }
    double updateAndReturnAvg(unsigned int frame) {
        values[frame] = time;
        return std::accumulate(values, values + PROFILER_VALUE_COUNT, 0.0) / PROFILER_VALUE_COUNT;
    }
};
