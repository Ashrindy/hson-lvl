#include "terrain-hierarchy.h"
#include "../../app.h"

static int selectedSet{ -1 };
static int selected{ -1 };

void TerrainHierarchy::renderPanel() {
    auto* app = Application::instance;
    auto& terrainManager = app->terrainManager;

    if (selectedSet != -1 && selected != -1) {
        auto& instance = terrainManager.terrainSets[selectedSet].instances[selected];
        glm::vec3 pos = instance.getPosition();
        if (ImGui::DragFloat3("position", &pos.x))
            app->enqueueAction([&instance, pos]() {
                instance.setPosition(pos);
            });

        ImGui::Separator();
    }

    unsigned int setIndex{ 0 };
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
            unsigned int index{ 0 };
            for (auto& instance : set.instances) {
                bool isSelected{ selectedSet == setIndex && selected == index };
                if (ImGui::Selectable(instance.name.c_str(), &isSelected)) {
                    selected = index;
                    selectedSet = setIndex;
                }
                index++;
            }

            ImGui::TreePop();
        }
        ImGui::PopID();
        setIndex++;
    }
}
