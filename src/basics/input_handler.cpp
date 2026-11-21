#include "input_handler.h"

InputHandler::InputHandler(GLFWwindow *window)
	: m_window(window), m_positionChange(0.0f), m_rotationChange(0.0f)
{
}

void InputHandler::processInput()
{
	if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(m_window, true);
	if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS)
		m_positionChange.z = -1.0f;
	else if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS)
		m_positionChange.z = 1.0f;
	else
		m_positionChange.z = 0.0f;
	if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS)
		m_positionChange.x = -1.0f;
	else if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS)
		m_positionChange.x = 1.0f;
	else
		m_positionChange.x = 0.0f;
	if (glfwGetKey(m_window, GLFW_KEY_SPACE) == GLFW_PRESS)
		m_positionChange.y = 1.0f;
	else if (glfwGetKey(m_window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
		m_positionChange.y = -1.0f;
	else
		m_positionChange.y = 0.0f;
}

Change InputHandler::getChange() const
{
	return Change(m_positionChange, m_rotationChange);
}
