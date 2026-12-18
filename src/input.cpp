#include "input.hpp"

std::array<bool, 1024> Input::m_keyStates;
Vector2 Input::m_cursorDelta = { 0.0, 0.0 };

void Input::RegisterWindow(const Window& window)
{
	GLFWwindow* glfwWindow = window.m_window;
	glfwSetInputMode(glfwWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	if (glfwRawMouseMotionSupported())
	{
		glfwSetInputMode(glfwWindow, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
	}

	glfwSetKeyCallback(glfwWindow, KeyCallback);
	glfwSetCursorPosCallback(glfwWindow, CursorCallback);
}

int Input::IsKeyPressed(int key) const
{
	if (key >= m_keyStates.size()) { return -1; }
	return m_keyStates.at(key);
}

Vector2 Input::GetCursorDelta() const
{
	return m_cursorDelta;
}

void Input::KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, GL_TRUE);
		return;
	}

	if (key >= 0 && key < m_keyStates.size())
	{
		m_keyStates[key] = true ? action == GLFW_PRESS : false;
	}
}

void Input::CursorCallback(GLFWwindow* window, double cursorX, double cursorY)
{
	static double previousCursorX = 0;
	static double previousCursorY = 0;
	static bool isFirstInput = true;
	if (isFirstInput)
	{
		previousCursorX = cursorX;
		previousCursorY = cursorY;
		isFirstInput = false;
		return;
	}

	m_cursorDelta.x = cursorX - previousCursorX;
	m_cursorDelta.y = cursorY - previousCursorY;
	previousCursorX = cursorX;
	previousCursorY = cursorY;
}

