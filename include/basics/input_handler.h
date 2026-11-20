#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

inline float deltaTime = 0.0f;
inline float lastFrame = 0.0f;

struct Change
{
    glm::vec3 positionChange;
    glm::vec3 rotationChange;
};
class InputHandler
{
private:
    glm::vec3 m_positionChange;
    glm::vec3 m_rotationChange;

    GLFWwindow *m_window;

    glm::vec2 lastMousePosition;

    bool firstMouseMovement = true;

public:
    float sensitivity = 0.001f;

    explicit InputHandler(GLFWwindow *window);
    void processInput();

    Change getChange() const;
};
#endif