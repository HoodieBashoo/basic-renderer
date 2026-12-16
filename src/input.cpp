#include "input.hpp"

Input::Input(const Window& window) :
	m_keyStates()
{
	// TODO: See if it would be possible to have a RegisterWindow functions to 
	//       make multiple windows use the KeyCallback function
	GLFWwindow* glfwWindow = window.m_window;
	glfwSetInputMode(glfwWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	if (glfwRawMouseMotionSupported())
	{
		glfwSetInputMode(glfwWindow, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
	}

	glfwSetKeyCallback(glfwWindow, KeyCallback);
}

void Input::KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods)
{
	// TODO: See if GetWindowUserPointer locks this in to just the window you Set as it. If so,
	//       set up a system for switching the "Current window" for inputs, and other stuff I suppose
	Window* const realWindow = Window::GetAssociatedWindow(static_cast<GLFWwindow*>(glfwGetWindowUserPointer(window)));
	realWindow->CloseWindow();
}

int Input::GetKeyState(int key) const
{
	return m_keyStates.at(key);
}
