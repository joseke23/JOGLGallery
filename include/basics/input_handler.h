#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
struct Change
{
    glm::vec3 positionChange;
    glm::vec3 rotationChange;
};
class InputHandler
{
    glm::vec3 m_positionChange;
    glm::vec3 m_rotationChange;

public:
    InputHandler(GLFWwindow *window);
    void processInput();

    Change getChange();
};
#endif