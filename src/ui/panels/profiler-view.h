#pragma once
#include "../panel.h"

class ProfilerView : public Panel {
public:
    virtual Properties getProperties() {
        return { .name = "Profiler", .position = { 150, 100 }, .size = { 300, 550 }, .pivot = { 0, 0 } };
    }

    virtual void renderPanel() override;
};
