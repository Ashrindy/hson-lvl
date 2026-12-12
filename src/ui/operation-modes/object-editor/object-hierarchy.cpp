#include "object-hierarchy.h"
#include "object-editor.h"
#include "../../../app.h"

void ObjectHierarchy::renderPanel() {
    auto* app = Application::instance;
    auto& objectManager = app->objectManager;
    auto* owner = getOwner<ObjectEditor>();

    for (auto& [name, layer] : objectManager.layers) {
        if (ImGui::TreeNode(name.c_str())) {
            for (auto& [guid, object] : layer.hson.objects) {
                auto* obj = layer.getObject(guid);
                bool selected{ owner->selection == obj };
                if (ImGui::Selectable(object.name.value().c_str(), &selected)) {
                    owner->selection = obj;
                }
            }

            ImGui::TreePop();
        }
    }
}
