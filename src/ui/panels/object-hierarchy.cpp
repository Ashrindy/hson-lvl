#include "object-hierarchy.h"
#include "../../app.h"

static int selectedLayer{ -1 };
static int selected{ -1 };

void ObjectHierarchy::renderPanel() {
    auto* app = Application::instance;
    auto& objectManager = app->objectManager;

    for (auto& [name, layer] : objectManager.layers) {
        if (ImGui::TreeNode(name.c_str())) {
            for (auto& [guid, object] : layer.hson.objects) {
                ImGui::Selectable(object.name.value().c_str());

                if (ImGui::BeginPopupContextItem()) {
                    auto* rtObject = layer.getObject(guid);
                    glm::vec3 pos{ rtObject->getPosition() };
                    if (ImGui::DragFloat3("Position", &pos.x))
                        rtObject->setPosition(pos);

                    ImGui::EndPopup();
                }
            }

            ImGui::TreePop();
        }
    }
}
