add_executable(hson-lvl
    "main.cpp"

    "app.h"
    "app.cpp"
    "log.h"
    "log.cpp"

    "engine/window.h"
    "engine/window.cpp"
    "engine/camera.h"
    "engine/camera.cpp"
    "engine/graphics/helpers.h"
    "engine/graphics/graphics.h"
    "engine/graphics/graphics.cpp"
    "engine/graphics/pipeline.h"
    "engine/graphics/pipeline.cpp"
    "engine/graphics/buffer.h"
    "engine/graphics/shader.h"
    "engine/graphics/shader.cpp"
    "engine/graphics/mesh.h"
    "engine/graphics/mesh.cpp"
    "engine/graphics/model.h"
    "engine/graphics/model.cpp"
    "engine/graphics/pipelines/imgui-pipeline.h"
    "engine/graphics/pipelines/imgui-pipeline.cpp"
    "engine/graphics/pipelines/basic-pipeline.h"
    "engine/graphics/pipelines/basic-pipeline.cpp"
    "engine/graphics/shaders/ps.h"
    "engine/graphics/shaders/vs.h"
)

target_precompile_headers(hson-lvl PRIVATE "pch.h")
