#include "log-view.h"
#include "../../log.h"

static size_t previousSize{ 0 };

void LogView::renderPanel() {
    auto* logHandler = LogHandler::instance;

    const auto min = ImGui::GetWindowContentRegionMin();
    const auto max = ImGui::GetWindowContentRegionMax();
    if (ImGui::BeginListBox("##Logs", { max.x - min.x, max.y - min.y })) {
        ImGui::PushTextWrapPos();
        for (const auto& log : logHandler->logs) {
            static constexpr ImVec4 colors[] = {
                { 1.0f, 1.0f,  1.0f,   1.0f },
                { 1.0f, 0.02f, 0.02f,  1.0f },
                { 1.0f, 0.78f, 0.054f, 1.0f }
            };
            ImGui::TextColored(colors[(int)log.type], "%s", log.message.c_str());
        }
        ImGui::PopTextWrapPos();

        if (previousSize != logHandler->logs.size())
            ImGui::SetScrollHereY();

        previousSize = logHandler->logs.size();

        ImGui::EndListBox();
    }
}
