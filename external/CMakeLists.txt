include(FetchContent)

add_subdirectory("SDL")

target_link_libraries(hson-lvl PRIVATE SDL3::SDL3)
