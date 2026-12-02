#include "terrain-hierarchy.h"
#include "../../app.h"

void TerrainHierarchy::renderPanel() {
    auto* app = Application::instance;
    auto& terrainManager = app->terrainManager;
    for (auto& set : terrainManager.terrainSets) {
        ImGui::PushID(set.name.c_str());
        bool isOpen = ImGui::TreeNode(set.name.c_str());
        if (ImGui::BeginPopupContextItem("instance")) {
            if (ImGui::Selectable("Enabled", set.visible)) {
                bool newVisibility{ !set.visible };
                app->enqueueAction([&set, newVisibility]() {
                    set.setVisible(newVisibility);
                });
            }

            ImGui::EndPopup();
        }

        if (isOpen) {
            for (auto& instance : set.instances) {
                ImGui::Selectable(instance.name.c_str());
            }

            ImGui::TreePop();
        }
        ImGui::PopID();
    }
}
