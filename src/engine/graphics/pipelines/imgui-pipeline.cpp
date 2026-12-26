#include "imgui-pipeline.h"
#include "../../../app.h"
#include "../../window.h"
#include "../../imgui-manager.h"
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_plume.h>
#include <implot.h>

void ImGuiPipeline::init(RenderContext& context) {
    ImGui::CreateContext();
    ImPlot::CreateContext();
    ImGui_ImplSDL3_InitForOther(AppWindow::instance->window);
    ImGui_ImplPlume_InitInfo initInfo{
        .rInterface = context.renderInterface.get(),
        .device = context.device.get(),
        .imageCount = FRAMES_IN_FLIGHT
    };
    ImGui_ImplPlume_Init(initInfo);
    ImGui_ImplPlume_CreateFontsTexture();

    auto& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    basicPipeline = Graphics::instance->addPipeline<BasicPipeline>();
    basicPipeline->pipelineInfo.camera = Application::instance->cameraManager.mainCamera;
}

void ImGuiPipeline::render(RenderContext& context) {
    commandList->clearColor(0, { 0.1f, 0.12f, 0.15f, 1.0f });
 
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGuiManager::instance->render();

    ImGui::Render();

    ImGui_ImplPlume_RenderDrawData(ImGui::GetDrawData(), commandList);
}

void ImGuiPipeline::shutdown() {
    ImGui_ImplPlume_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}
