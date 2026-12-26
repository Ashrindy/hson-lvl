#include "desktop.h"

void Desktop::init() {
    toolbar.init();
}

void Desktop::render() {
    toolbar.render();

    ImGuiViewport* imguiViewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(imguiViewport->Pos);
    ImGui::SetNextWindowSize(imguiViewport->Size);
    ImGui::SetNextWindowViewport(imguiViewport->ID);

    ImGuiWindowFlags windowFlags =
        ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoNavFocus | ImGuiWindowFlags_NoBackground;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 0, 0 });
    ImGui::Begin("DockSpace Window", nullptr, windowFlags);
    ImGui::PopStyleVar(3);

    ImGui::SetCursorPosY(ImGui::GetFrameHeight());

    ImGui::DockSpace(ImGui::GetID("DockSpace"), { 0, 0 }, ImGuiDockNodeFlags_PassthruCentralNode);

    if (currentOpMode)
        currentOpMode->render();

    for (auto& panel : panels)
        panel->render();

    ImGui::End();
}
