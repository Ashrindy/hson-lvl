#pragma once
#include "../panel.h"

class Viewport : public Panel {
public:
    virtual Properties getProperties() {
        return { .name = "Viewport", .position = { 150, 100 }, .size = { 500, 350 }, .pivot = { 0, 0 } };
    }

	ImVec2 size{};
	bool isHovered{ false };

    virtual void renderPanel() override;
};
