#pragma once

class Desktop;

class ImGuiManager {
public:
    Desktop* desktop{ nullptr };

    void init();
    void render();

    static ImGuiManager* instance;
};
