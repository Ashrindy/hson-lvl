project("implot")

file(GLOB IMPLOT_SOURCES
    implot/implot.cpp
    implot/implot_items.cpp
)

add_library(implot STATIC ${IMPLOT_SOURCES})

target_include_directories(implot PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/implot
)

target_link_libraries(implot PUBLIC imgui)
