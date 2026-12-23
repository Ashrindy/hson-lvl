#include "toolbar.h"
#include <imgui.h>

void ToolBar::init() {

}

void ToolBar::render() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {

			ImGui::EndMenu();
		}

        ImGui::EndMainMenuBar();
    }
}
