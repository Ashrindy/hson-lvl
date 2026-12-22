#pragma once

class FrameTimer {
public:
    TimeMeasure<std::milli> timeMeasure{};
    TimeMeasure<> fpsTimeMeasure{};

    void update();
    inline double deltaTime() const {
        return timeMeasure.time / 1000;
    }
    inline double frameTime() const {
        return timeMeasure.time;
    }
    inline double fps() const {
        return fpsTimeMeasure.time;
    }
};
