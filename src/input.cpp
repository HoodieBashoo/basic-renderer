#include "input.hpp"

void Input::RegisterWindow(const Window& window)
{
	GLFWwindow* glfwWindow = window.m_window;
	glfwSetInputMode(glfwWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	if (glfwRawMouseMotionSupported())
	{
		glfwSetInputMode(glfwWindow, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
	}

	glfwSetKeyCallback(glfwWindow, KeyCallback);
}

int Input::GetKeyState(int key) const
{
	return m_keyStates.at(key);
}

void Input::KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods)
{
	glfwSetWindowShouldClose(window, GL_TRUE);
}
