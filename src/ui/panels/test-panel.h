#pragma once
#include "../panel.h"

class TestPanel : public Panel {
public:
    virtual Properties getProperties() {
        return { .name = "TestPanel", .position = { 150, 100 }, .size = { 100, 350 }, .pivot = { 0, 0 } };
    }

    virtual void renderPanel() override;
};
