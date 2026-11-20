cmake_minimum_required(VERSION 3.23)

project(JOGLGallery)


add_executable(main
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

    
)

target_link_libraries(main PRIVATE glfw)

target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/external
    ${CMAKE_CURRENT_SOURCE_DIR}/include/basics
    ${CMAKE_CURRENT_SOURCE_DIR}/include/resources
    ${CMAKE_CURRENT_SOURCE_DIR}/include/scene_graph

)