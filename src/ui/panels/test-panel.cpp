#include "test-panel.h"
#include "../../app.h"

void TestPanel::renderPanel() {
    ImGui::Text("i'm a imgui pipeline.. and a test panel.. what..");
    ImGui::Checkbox("frozen frustum", &Application::instance->cameraManager.mainCamera->frustum.frozen);
}
