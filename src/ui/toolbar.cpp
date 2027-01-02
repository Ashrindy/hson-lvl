#include "toolbar.h"
#include <imgui.h>
#include "../app.h"

void ToolBar::init() {

}

void ToolBar::render() {
    auto* app = Application::instance;
    auto* selectedTemplate = app->templateManager.selectedTemplate;
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::BeginMenu("Load Stage")) {
                if (selectedTemplate)
                    for (auto& stage : selectedTemplate->config.stages)
                        if (ImGui::MenuItem(stage.displayName.c_str()))
                            app->enqueueAction([selectedTemplate, &stage]() { Application::instance->stageManager.loadStage(selectedTemplate->config, stage); });

			    ImGui::EndMenu();
            }

            if (ImGui::MenuItem("Save Stage")) {
                app->stageManager.saveLoaded();
            }

			ImGui::EndMenu();
		}

        ImGui::EndMainMenuBar();
    }
}
