add_executable(hson-lvl
    "main.cpp"

    "app.h"
    "app.cpp"
    "log.h"
    "log.cpp"

    "engine/window.h"
    "engine/window.cpp"
    "engine/graphics/graphics.h"
    "engine/graphics/graphics.cpp"
    "engine/graphics/pipelines/imgui-pipeline.h"
    "engine/graphics/pipelines/imgui-pipeline.cpp"
)

target_precompile_headers(hson-lvl PRIVATE "pch.h")
