cmake_minimum_required(VERSION 4.2)
project(MyRaylib)
set(CMAKE_CXX_STANDARD 26)

# ── Use system-installed raylib ────────────────────────────────
set(RAYLIB_ROOT "C:/raylib")    # V 6.0

add_library(raylib STATIC IMPORTED)
set_target_properties(raylib PROPERTIES
        IMPORTED_LOCATION "${RAYLIB_ROOT}/lib/libraylib.a"
        INTERFACE_INCLUDE_DIRECTORIES "${RAYLIB_ROOT}/include"
)

# Windows system libs raylib depends on
target_link_libraries(raylib INTERFACE winmm gdi32 opengl32)

# ── Root-level files (main.cpp, settings.h live at project root) ──
set(ROOT_SOURCES
        main
        SMS
        tutorial
        maindrawcube
)

# ── ImGui + rlImGui ───────────────────────────────────────────
# imgui 1.92.8, documentation stated 1.92.7 but the recent version works fine
set(IMGUI_DIR   "${RAYLIB_ROOT}/imgui-1.92.8")
set(RLIMGUI_DIR "${RAYLIB_ROOT}/rlImGui-Raylib_6_0") # rlImGui for Raylib 6.0

set(IMGUI_SOURCES
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${RLIMGUI_DIR}/rlImGui.cpp
)

# ── Build root-level executables ──────────────────────────────
foreach(CHAPTER ${ROOT_SOURCES})    # loops over ROOT_SOURCES
    add_executable(${CHAPTER} ${CHAPTER}.cpp Customcamera.cpp)   # each ROOT_SOURCES have its own .exe
    # private means build only this target (ROOT_SOURCES)
    # links raylib.a into .exe (executable)
    target_link_libraries(${CHAPTER} PRIVATE raylib)
    # adds search path to your project root
    target_include_directories(${CHAPTER} PRIVATE ${CMAKE_SOURCE_DIR})

    # Only SMS needs imgui
    if(CHAPTER STREQUAL "SMS"
            OR CHAPTER STREQUAL "main")
        target_sources(${CHAPTER} PRIVATE ${IMGUI_SOURCES})
        target_include_directories(${CHAPTER} PRIVATE ${IMGUI_DIR} ${RLIMGUI_DIR})
    endif()

    # command after the executable is successfully built
    add_custom_command(TARGET ${CHAPTER} POST_BUILD
            # path to make.exe -E switch to cross-platform mode
            # copy_directory works cross-platform to copy
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            # assets folder
            "${CMAKE_SOURCE_DIR}/assets"
            # output path at build time not at CMake configure time
            "$<TARGET_FILE_DIR:${CHAPTER}>/assets"
    )
endforeach()