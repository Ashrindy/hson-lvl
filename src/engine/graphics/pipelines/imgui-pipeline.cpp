#include "imgui-pipeline.h"
#include "../../window.h"
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_plume.h>

void ImGuiPipeline::init(RenderContext& context) {
    ImGui::CreateContext();
    ImGui_ImplSDL3_InitForOther(Window::instance->window);
    ImGui_ImplPlume_InitInfo initInfo{
        .rInterface = context.renderInterface.get(),
        .device = context.device.get()
    };
    ImGui_ImplPlume_Init(initInfo);
    ImGui_ImplPlume_CreateFontsTexture();

    //basicPipeline = Graphics::instance->addPipeline<BasicPipeline>();
}

void ImGuiPipeline::render(RenderContext& context) {
    //commandList->clearColor(0, { 0.1f, 0.12f, 0.15f, 1.0f });

    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Test");
    ImGui::Text("i'm the imgui rendering pipeline.. what.");
    // Somehow make the GPU wait till the BasicPipeline command list gets finished, seems to be a missing feature in plume..
    // ImGui::Image(basicPipeline->screenDs.get(), { 100, 100 });
    ImGui::End();

    ImGui::Render();

    ImGui_ImplPlume_RenderDrawData(ImGui::GetDrawData(), commandList.get());
}

void ImGuiPipeline::shutdown() {
    ImGui_ImplPlume_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}
