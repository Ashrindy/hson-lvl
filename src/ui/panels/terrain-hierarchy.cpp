#include "terrain-hierarchy.h"
#include "../../app.h"

void TerrainHierarchy::renderPanel() {
    auto& terrainManager = Application::instance->terrainManager;
    for (auto& set : terrainManager.terrainSets) {
        if (ImGui::TreeNode(set.name.c_str())) {
            for (auto& instance : set.instances) {
                ImGui::Selectable(instance.name.c_str());
            }

            ImGui::TreePop();
        }
    }
}
