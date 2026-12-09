#pragma once

class ImGuiPipeline;
class Desktop;

class ImGuiManager {
public:
    Desktop* desktop{ nullptr };
    ImGuiPipeline* imguiPipeline{ nullptr };

    void init();
    void render();

    static ImGuiManager* instance;
};
