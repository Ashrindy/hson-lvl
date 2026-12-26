#include "object-hierarchy.h"
#include "object-editor.h"
#include "../../../app.h"
#include <misc/cpp/imgui_stdlib.h>

void ObjectHierarchy::renderPanel() {
    auto* app = Application::instance;
    auto& objectManager = app->objectManager;
    auto* owner = getOwner<ObjectEditor>();

    ImGui::InputText("###search", &owner->searchValue);

    for (auto& [name, layer] : objectManager.layers) {
        if (!owner->searchValue.empty()) {
            bool searchedObjects = std::any_of(layer.hson.objects.begin(), layer.hson.objects.end(), [owner](const auto& x) {
                return owner->matches(x.second.name.value());
            });
            if (!searchedObjects && !owner->matches(name)) continue;
        }

        if (ImGui::TreeNode(name.c_str())) {
            for (auto& [guid, object] : layer.hson.objects) {
                if (!owner->matches(object.name.value())) continue;

                auto* obj = layer.getObject(guid);
                bool selected{ owner->selection == obj };
                if (ImGui::Selectable(object.name.value().c_str(), &selected)) {
                    owner->select(obj);
                }
            }

            ImGui::TreePop();
        }
    }
}
