cmake_minimum_required(VERSION 3.16)
project(ImageProcessingGUI CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configure GLFW build options (build static lib, skip tests and examples)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# Add GLFW source directory
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/glfw-3.4)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/imgui
    ${CMAKE_CURRENT_SOURCE_DIR}/glfw-3.4/include
)

# ImGui Source files with explicit full paths
set(IMGUI_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_draw.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_tables.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_widgets.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_demo.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_impl_glfw.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_impl_opengl3.cpp
)

# Main executable
add_executable(ImageGUI
    ${CMAKE_CURRENT_SOURCE_DIR}/gui_main.cpp
    ${IMGUI_SOURCES}
)

# Link Libraries
target_link_libraries(ImageGUI PRIVATE
    glfw
    opengl32
)

# Copy images to output binary directory so relative paths work in Visual Studio
file(GLOB SAMPLE_IMAGES 
    "${CMAKE_CURRENT_SOURCE_DIR}/*.jpg"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.bmp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.png"
)

foreach(IMG_FILE ${SAMPLE_IMAGES})
    add_custom_command(TARGET ImageGUI POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${IMG_FILE}"
        "$<TARGET_FILE_DIR:ImageGUI>"
    )
endforeach()
