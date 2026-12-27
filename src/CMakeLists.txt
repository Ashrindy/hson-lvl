add_executable(hson-lvl
    "main.cpp"

    "app.h"
    "app.cpp"
    "shaders.h"
    "shaders.cpp"
    "time-measure.h"
    "frame-timer.h"
    "frame-timer.cpp"
    "log.h"
    "log.cpp"

    "io/needle-archive.h"
    "io/needle-archive.cpp"
    "io/mirage-model.h"
    "io/mirage-model.cpp"
    "io/texture.h"
    "io/texture.cpp"
    "io/ifile.h"
    "io/ifile.cpp"
    "io/idirectory.h"
    "io/idirectory.cpp"
    "io/directory.h"
    "io/directory.cpp"
    "io/file.h"
    "io/file.cpp"
    "io/gismo.h"
    "io/gismo.cpp"
    "io/pointcloud.h"
    "io/density-pointcloud.h"
    "io/density-setting.h"
    "io/memory-file.h"
    "io/memory-file.cpp"
    "io/pac-file.h"
    "io/pac-file.cpp"
    "io/pac-directory.h"
    "io/pac-directory.cpp"
    "io/hedgelib-helpers.h"
    "engine/window.h"
    "engine/window.cpp"
    "engine/camera.h"
    "engine/camera.cpp"
    "engine/camera-manager.h"
    "engine/camera-manager.cpp"
    "engine/object-manager.h"
    "engine/object-manager.cpp"
    "engine/imgui-manager.h"
    "engine/imgui-manager.cpp"
    "engine/include-manager.h"
    "engine/include-manager.cpp"
    "engine/stage-manager.h"
    "engine/stage-manager.cpp"
    "engine/terrain-manager.h"
    "engine/terrain-manager.cpp"
    "engine/primitive-shapes-manager.h"
    "engine/primitive-shapes-manager.cpp"
    "engine/templates/lua-api.h"
    "engine/templates/global.cpp"
    "engine/templates/vector3.cpp"
    "engine/templates/vector4.cpp"
    "engine/templates/matrix4x4.cpp"
    "engine/templates/object.cpp"
    "engine/templates/stage-data.cpp"
    "engine/templates/object-parameters.cpp"
    "engine/templates/gismo.cpp"
    "engine/template-manager.h"
    "engine/template-manager.cpp"
    "engine/texture-streaming-manager.h"
    "engine/texture-streaming-manager.cpp"
    "engine/pac-manager.h"
    "engine/pac-manager.cpp"
    "engine/graphics/aabb.h"
    "engine/graphics/aabb.cpp"
    "engine/graphics/compute.h"
    "engine/graphics/compute.cpp"
    "engine/graphics/helpers.h"
    "engine/graphics/helpers.cpp"
    "engine/graphics/graphics.h"
    "engine/graphics/graphics.cpp"
    "engine/graphics/texture.h"
    "engine/graphics/texture.cpp"
    "engine/graphics/pipeline.h"
    "engine/graphics/pipeline.cpp"
    "engine/graphics/pipeline-worker.h"
    "engine/graphics/pipeline-worker.cpp"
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
    "ui/desktop.h"
    "ui/desktop.cpp"
    "ui/operation-mode.h"
    "ui/operation-mode.cpp"
    "ui/toolbar.h"
    "ui/toolbar.cpp"
    "ui/panel.h"
    "ui/panel.cpp"
    "ui/panels/test-panel.h"
    "ui/panels/test-panel.cpp"
    "ui/panels/profiler-view.h"
    "ui/panels/profiler-view.cpp"
    "ui/panels/terrain-hierarchy.h"
    "ui/panels/terrain-hierarchy.cpp"
    "ui/operation-modes/object-editor/object-editor.h"
    "ui/operation-modes/object-editor/object-editor.cpp"
    "ui/operation-modes/object-editor/object-hierarchy.h"
    "ui/operation-modes/object-editor/object-hierarchy.cpp"
    "ui/operation-modes/object-editor/object-inspector.h"
    "ui/operation-modes/object-editor/object-inspector.cpp"
    "ui/panels/log-view.h"
    "ui/panels/log-view.cpp"
    "ui/panels/viewport.h"
    "ui/panels/viewport.cpp"
    "ui/behaviors/selection-behavior.h"
    "ui/behaviors/search-behavior.h"
)

set_property(TARGET hson-lvl PROPERTY CXX_STANDARD 20)

target_precompile_headers(hson-lvl PRIVATE "pch.h")

set(HSON_LVL_SHADER_DIR ${CMAKE_CURRENT_SOURCE_DIR}/engine/graphics/shaders)
set(HSON_LVL_COMPILED_SHADER_DIR ${CMAKE_BINARY_DIR}/compiled_shaders)
target_include_directories(hson-lvl PUBLIC ${HSON_LVL_COMPILED_SHADER_DIR})

file(GLOB_RECURSE HSON_LVL_SHADER_SOURCES CONFIGURE_DEPENDS
    ${HSON_LVL_SHADER_DIR}/*.vert
    ${HSON_LVL_SHADER_DIR}/*.frag
)

file(GLOB HSON_LVL_COMPILED_SHADERS
    ${HSON_LVL_COMPILED_SHADER_DIR}/*.h
)

if(${CMAKE_HOST_SYSTEM_NAME} STREQUAL "Windows")
    set(HSON_LVL_SHADER_COMPILER ${HSON_LVL_TOOLS}/shader-compiler.exe)
elseif(${CMAKE_HOST_SYSTEM_NAME} STREQUAL "Linux")
    set(HSON_LVL_SHADER_COMPILER ${HSON_LVL_TOOLS}/shader-compiler)
endif()

add_custom_target(compile_shaders
    COMMAND ${HSON_LVL_SHADER_COMPILER}
            ${HSON_LVL_COMPILED_SHADER_DIR}
            ${HSON_LVL_SHADER_DIR}
    DEPENDS ${HSON_LVL_SHADER_SOURCES}
    COMMENT "Compiling shaders..."
    VERBATIM
)

add_dependencies(hson-lvl compile_shaders)

add_custom_command(
    TARGET hson-lvl
    PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${HSON_LVL_TEMPLATES}
        ${CMAKE_BINARY_DIR}/src/templates
)

add_custom_command(
    TARGET hson-lvl
    PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${HSON_LVL_RESOURCES}
        ${CMAKE_BINARY_DIR}/src/res
)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
