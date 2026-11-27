include(FetchContent)
find_package(Vulkan REQUIRED)

set(SDL_VULKAN_ENABLED ON CACHE BOOL "")
add_subdirectory("SDL")
add_subdirectory("plume")
add_subdirectory("imgui")
add_subdirectory("imgui-impl-plume")

target_link_libraries(hson-lvl PRIVATE imgui imgui-impl-plume plume Vulkan::Vulkan SDL3::SDL3)
