#include "input.hpp"

Input::Input(GLFWwindow* window) :
	m_window(window),
	m_keyStates()
{
	glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	if (glfwRawMouseMotionSupported())
	{
		glfwSetInputMode(m_window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
	}
}

int Input::GetKeyState(int key) const
{
	return m_keyStates.at(key);
}
