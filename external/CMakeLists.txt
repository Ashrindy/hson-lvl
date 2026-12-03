include(FetchContent)
FetchContent_Declare(glm		GIT_REPOSITORY https://github.com/g-truc/glm.git)
FetchContent_Declare(mio		GIT_REPOSITORY https://github.com/vimpunk/mio.git)
FetchContent_MakeAvailable(glm mio)

find_package(Vulkan REQUIRED)

set(SDL_TESTS OFF CACHE BOOL "")
set(SDL_EXAMPLES OFF CACHE BOOL "")
set(PLUME_SDL3_VULKAN_ENABLED ON CACHE BOOL "")
set(PLUME_BUILD_D3D12 OFF CACHE BOOL "")
add_subdirectory("SDL")
add_subdirectory("plume")
add_subdirectory("imgui")
add_subdirectory("imgui-impl-plume")
add_subdirectory("hedgelib")
add_subdirectory("dds_image")

target_link_libraries(hson-lvl PRIVATE imgui imgui-impl-plume glm plume Vulkan::Vulkan SDL3::SDL3 HedgeLib dds_image mio)
