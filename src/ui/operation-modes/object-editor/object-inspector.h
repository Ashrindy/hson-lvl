#pragma once
#include "../../panel.h"

class ObjectInspector : public Panel {
public:
    virtual Properties getProperties() {
        return { .name = "Object Inspector", .position = { 150, 100 }, .size = { 100, 350 }, .pivot = { 0, 0 } };
    }

    virtual void renderPanel() override;
};
