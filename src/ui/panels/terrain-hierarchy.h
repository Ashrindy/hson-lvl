#pragma once
#include "../panel.h"

class TerrainHierarchy : public Panel {
public:
    virtual Properties getProperties() {
        return { .name = "Terrain Hierarchy", .position = { 150, 100 }, .size = { 100, 350 }, .pivot = { 0, 0 } };
    }

    virtual void renderPanel() override;
};
