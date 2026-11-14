#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H
#include <GLFW/glfw3.h>
class InputHandler
{
public:
    InputHandler(GLFWwindow *window);
    void processInput();
};
#endif