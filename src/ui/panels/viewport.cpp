#include "viewport.h"
#include "../desktop.h"
#include "../../app.h"
#include "../../engine/graphics/pipelines/imgui-pipeline.h"
#include <ImGuizmo.h>
#include <imgui_internal.h>

void Viewport::renderPanel() {
    auto* app = Application::instance;
    auto& imguiManager = app->imguiManager;
    auto* desktop = imguiManager.desktop;
    auto* imguiPipeline = imguiManager.imguiPipeline;
    auto* basicPipeline = imguiPipeline->basicPipeline;
	size = ImGui::GetContentRegionAvail();
    if (basicPipeline->width != size.x || basicPipeline->height != size.y) {
        unsigned int newWidth{ (unsigned int)size.x };
        unsigned int newHeight{ (unsigned int)size.y };
        app->enqueueAction([newWidth, newHeight, basicPipeline](){
            basicPipeline->resize(newWidth, newHeight, Graphics::instance->renderContext);
        });
    }

    auto pos = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddCallback([](const ImDrawList* parent_list, const ImDrawCmd* cmd) {
        auto* imguiPipeline = (ImGuiPipeline*)cmd->UserCallbackData;
        auto* cmdList = imguiPipeline->commandList;
        cmdList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderTextureBarrier{ imguiPipeline->basicPipeline->screenTex.get(), plume::RenderTextureLayout::SHADER_READ });
    }, imguiPipeline);
	ImGui::Image(basicPipeline->screenDs.get(), size);

	ImGuizmo::BeginFrame();
	ImGuizmo::SetDrawlist(ImGui::GetWindowDrawList());
	ImGuizmo::SetRect(pos.x, pos.y, (float)size.x, (float)size.y);
	ImGuizmo::SetAlternativeWindow(ImGui::GetCurrentWindow());
    auto* selectionBehavior = desktop->selectionBehavior;
    auto* camera = basicPipeline->pipelineInfo.camera;
    if (selectionBehavior) {
        if (selectionBehavior->hasSelection()) {
            std::vector<glm::mat4> selection = selectionBehavior->getMatrices();
            if (selection.size() == 1) {
                auto viewMat = camera->viewMatrix();
                auto projMat = camera->projMatrix();
                projMat[1][1] *= -1;
                auto selected = selection[0];
                if (ImGuizmo::Manipulate(
                    (const float*)&viewMat, 
                    (const float*)&projMat, 
                    ImGuizmo::OPERATION::TRANSLATE | ImGuizmo::OPERATION::ROTATE, 
                    ImGuizmo::MODE::LOCAL, (float*)&selected)) 
                {
                    selectionBehavior->updateSelection({ selected });
                }
            }
        }
    }

    app->cameraManager.canControl = ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows);
}
