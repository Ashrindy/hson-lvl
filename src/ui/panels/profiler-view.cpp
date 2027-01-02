#include "profiler-view.h"
#include <implot.h>
#include "../../app.h"
#include "../../engine/graphics/pipeline.h"

static unsigned int currentFrame{ 0 };

void ProfilerView::renderPanel() {
    auto* app = Application::instance;
    auto* graphics = Graphics::instance;

    currentFrame = (currentFrame + 1) % PROFILER_VALUE_COUNT;

    if (ImPlot::BeginPlot("Frame Time")) {
        ImPlot::SetupAxisLimits(ImAxis_X1, 0, PROFILER_VALUE_COUNT);
        ImPlot::SetupAxisLimits(ImAxis_Y1, 0, 4);
        ImPlot::SetupAxis(ImAxis_X1, nullptr, ImPlotAxisFlags_Lock);
        ImPlot::SetupAxis(ImAxis_Y1, "ms", ImPlotAxisFlags_LockMin);

        ImPlotSpec imPlotSpec{};
        imPlotSpec.Offset = currentFrame;
        for (auto& pipelineWorker : graphics->pipelineWorkers) {
            auto* pipeline = pipelineWorker.pipeline;
            char name[0x100];
            snprintf(name, sizeof(name), "%s - Compute Time", pipeline->getName());
            ImPlot::PlotLine(name, pipeline->computeTime.values, PROFILER_VALUE_COUNT, 1.0, 0.0, imPlotSpec);
            snprintf(name, sizeof(name), "%s - Graphics Time", pipeline->getName());
            ImPlot::PlotLine(name, pipeline->graphicsTime.values, PROFILER_VALUE_COUNT, 1.0, 0.0, imPlotSpec);
        }

        ImPlot::PlotLine("Frame Time", app->frameTimer.timeMeasure.values, PROFILER_VALUE_COUNT, 1.0, 0.0, imPlotSpec);

        ImPlot::EndPlot();
    }

    ImGui::Text("FPS: %f", app->frameTimer.fps());
    ImGui::Text("FPS Avg: %f", app->frameTimer.fpsTimeMeasure.updateAndReturnAvg(currentFrame));
    ImGui::Text("Frame Time: %f ms", app->frameTimer.frameTime());
    ImGui::Text("Frame Time Avg: %f ms", app->frameTimer.timeMeasure.updateAndReturnAvg(currentFrame));

    ImGui::Text("GPU Name: %s", graphics->gpuName.c_str());
    ImGui::Text("CPU Name: %s", graphics->cpuName.c_str());
    double totalGpuTime{ 0 };
    for (auto& pipelineWorker : graphics->pipelineWorkers) {
        auto* pipeline = pipelineWorker.pipeline;
        ImGui::Text(pipeline->getName());
        ImGui::Indent();
        double computeTimeAvg = pipeline->computeTime.updateAndReturnAvg(currentFrame);
        double graphicsTimeAvg = pipeline->graphicsTime.updateAndReturnAvg(currentFrame);
        ImGui::Text("Compute Time Avg: %f ms; Graphics Time Avg: %f ms;", computeTimeAvg, graphicsTimeAvg);
        totalGpuTime += pipeline->computeTime.time + pipeline->graphicsTime.time;
        ImGui::Unindent();
    }
    ImGui::Text("Total GPU Time Avg: %f ms", totalGpuTime);

    bool vsync{ graphics->swapChain->isVsyncEnabled() };
    if (ImGui::Checkbox("Vsync", &vsync))
        graphics->swapChain->setVsyncEnabled(vsync);

    ImGui::SeparatorText("Load Times");
    ImGui::Text("Total load time: %f s", app->stageManager.loadedStage.loadTime);
    ImGui::Text("Total save time: %f s", app->stageManager.loadedStage.saveTime);
    if (ImGui::TreeNode("Object Manager")) {
        ImGui::Text("Total load time: %f s", app->objectManager.loadTime.time);
        if (ImGui::TreeNode("Layers")) {
            for (const auto& [name, layer] : app->objectManager.layers) {
                ImGui::Text("%s", name.c_str());
                ImGui::Indent();
                ImGui::Text("File Parse Time: %f s; Load Time: %f s;", layer.fileParseTime.time, layer.loadTime.time);
                ImGui::Unindent();
            }
            ImGui::TreePop();
        }
        ImGui::TreePop();
    }
    if (ImGui::TreeNode("Terrain Manager")) {
        ImGui::Text("Total load time: %f s", app->terrainManager.loadTime.time);
        ImGui::Text("Density load time: %f s", app->terrainManager.densityLoadTime.time);
        if (ImGui::TreeNode("Sets")) {
            for (const auto& set : app->terrainManager.terrainSets) {
                ImGui::Text("%s", set.name.c_str());
                ImGui::Indent();
                ImGui::Text("Load Time: %f s;", set.loadTime.time);
                ImGui::Unindent();
            }
            ImGui::TreePop();
        }
        ImGui::TreePop();
    }
}
