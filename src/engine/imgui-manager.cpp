#include "imgui-manager.h"
#include "../ui/desktop.h"

ImGuiManager* ImGuiManager::instance{ nullptr };

void ImGuiManager::init() {
    desktop = new Desktop{};
    desktop->init();

    instance = this;
}

void ImGuiManager::render() {
    desktop->render();
}
