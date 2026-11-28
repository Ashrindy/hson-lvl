#include "imgui-manager.h"

ImGuiManager* ImGuiManager::instance{ nullptr };

void ImGuiManager::init() {
    instance = this;
}

void ImGuiManager::render() {
    
}
