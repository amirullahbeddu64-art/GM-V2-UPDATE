cmake_minimum_required(VERSION 3.18)
project(gm_v2)

set(CMAKE_SHARED_LINKER_FLAGS "-Wl,-z,max-page-size=16384")

file(GLOB AND64_SRC "And64InlineHook/*.S")

add_library(gm_v2 SHARED
    main.cpp
    menu.cpp
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/backends/imgui_impl_opengl3.cpp
    And64InlineHook/And64InlineHook.cpp
    ${AND64_SRC}
)

target_include_directories(gm_v2 PRIVATE imgui imgui/backends And64InlineHook)
target_link_libraries(gm_v2 log android dl EGL GLESv3)
