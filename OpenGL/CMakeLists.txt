cmake_minimum_required(VERSION 3.20)

project(OpenGLProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm REQUIRED)

file(GLOB_RECURSE SRC_FILES
    src/*.cpp
)

file(GLOB IMGUI_SRC
    src/vendor/imgui/*.cpp
    src/vendor/imgui/backends/imgui_impl_glfw.cpp
    src/vendor/imgui/backends/imgui_impl_opengl3.cpp
)

add_executable(OpenGLProject
    ${SRC_FILES}
    ${IMGUI_SRC}
    src/vendor/stb_image/stb_image.cpp
)

target_include_directories(OpenGLProject PRIVATE
    src
    src/vendor
    src/vendor/imgui
    src/vendor/imgui/backends
)

target_link_libraries(OpenGLProject PRIVATE
    OpenGL::GL
    glfw
    GLEW::GLEW
    glm::glm
)

target_compile_definitions(OpenGLProject PRIVATE
    $<$<CONFIG:Debug>:_DEBUG>
)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(OpenGLProject PRIVATE
        -fdiagnostics-color=always
        -Wall
        -Wextra
    )
endif()
