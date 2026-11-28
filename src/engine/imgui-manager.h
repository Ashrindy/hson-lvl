#pragma once

class ImGuiManager {
public:
    void init();
    void render();

    static ImGuiManager* instance;
};
