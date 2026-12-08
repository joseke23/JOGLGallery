cmake_minimum_required(VERSION 3.23)

project(JOGLGallery)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)

FetchContent_MakeAvailable(glfw)
add_executable(Robbie
    src/main.cpp
    src/glad.c
    src/resources/resource_manager.cpp
    src/resources/texture.cpp
    src/resources/mesh.cpp
    src/resources/material.cpp
    src/resources/shader.cpp

    src/basics/renderer.cpp
    src/basics/camera.cpp
    src/basics/model.cpp
    src/basics/light.cpp
    src/basics/input_handler.cpp

    src/scene_graph/sg_node.cpp
    src/scene_graph/sg_model_node.cpp
    src/scene_graph/sg_light_node.cpp
    src/scene_graph/sg_transform_node.cpp
    src/scene_graph/sg_root.cpp

    src/custom_nodes/skybox.cpp
    src/custom_nodes/robot.cpp
    src/custom_nodes/phone.cpp
    src/custom_nodes/gallery.cpp
    src/custom_nodes/sculpture.cpp
    src/custom_nodes/cloud.cpp
    src/custom_nodes/robot_head.cpp
    src/custom_nodes/dog.cpp

    
)

target_link_libraries(Robbie PRIVATE glfw)

target_include_directories(Robbie PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/external
    ${CMAKE_CURRENT_SOURCE_DIR}/include/basics
    ${CMAKE_CURRENT_SOURCE_DIR}/include/resources
    ${CMAKE_CURRENT_SOURCE_DIR}/include/scene_graph
    ${CMAKE_CURRENT_SOURCE_DIR}/include/custom_nodes

)