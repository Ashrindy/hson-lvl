#include "viewport.h"
#include "../../app.h"
#include "../../engine/graphics/pipelines/imgui-pipeline.h"
#include <ImGuizmo.h>
#include <imgui_internal.h>

void Viewport::renderPanel() {
    auto* app = Application::instance;
    auto* imguiPipeline = app->imguiManager.imguiPipeline;
    auto* basicPipeline = imguiPipeline->basicPipeline;
	size = ImGui::GetContentRegionAvail();
    if (basicPipeline->width != size.x || basicPipeline->height != size.y) {
        unsigned int newWidth{ (unsigned int)size.x };
        unsigned int newHeight{ (unsigned int)size.y };
        app->enqueueAction([newWidth, newHeight, basicPipeline](){
            basicPipeline->resize(newWidth, newHeight, Graphics::instance->renderContext);
        });
    }

    ImGui::GetWindowDrawList()->AddCallback([](const ImDrawList* parent_list, const ImDrawCmd* cmd) {
        auto* imguiPipeline = (ImGuiPipeline*)cmd->UserCallbackData;
        auto* cmdList = imguiPipeline->commandList;
        cmdList->barriers(plume::RenderBarrierStage::GRAPHICS, plume::RenderTextureBarrier{ imguiPipeline->basicPipeline->screenTex.get(), plume::RenderTextureLayout::SHADER_READ });
    }, imguiPipeline);
	ImGui::Image(basicPipeline->screenDs.get(), size);

    auto pos = ImGui::GetCursorScreenPos();
	ImGuizmo::BeginFrame();
	ImGuizmo::SetDrawlist(ImGui::GetForegroundDrawList());
	ImGuizmo::SetRect(pos.x, pos.y, (float)size.x, (float)size.y);
	ImGuizmo::SetAlternativeWindow(ImGui::GetCurrentWindow());

    isHovered = ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows);
}
