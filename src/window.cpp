#include "window.hpp"

Window::Window(const std::string& windowName, int width, int height) :
	m_window(nullptr),
	m_bufferWidth(0), m_bufferHeight(0),
	m_failureFlag(false)
{
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	m_window = std::make_unique<GLFWwindow>(glfwCreateWindow(width, height, windowName.c_str(), NULL, NULL));
	if (!m_window)
	{
		std::cout << "Failed to create window: " << windowName << " | Width: " << width << " Height: " << height << std::endl;
		m_failureFlag = true;
	}
	glfwMakeContextCurrent(m_window.get());

	glfwGetFramebufferSize(m_window.get(), &m_bufferWidth, &m_bufferHeight);
}

Window::Window(Window&& other) noexcept :
	m_window(std::move(other.m_window)),
	m_bufferWidth(other.m_bufferWidth), m_bufferHeight(other.m_bufferHeight),
	m_failureFlag(other.m_failureFlag)
{
	other.m_window = nullptr;
}

Window& Window::operator=(Window&& other) noexcept
{
	CloseWindow();

	m_window = std::move(other.m_window);
	m_bufferWidth = other.m_bufferWidth;
	m_bufferHeight = other.m_bufferHeight;
	m_failureFlag = other.m_failureFlag;

	other.m_window = nullptr;
}

Window::~Window()
{
	CloseWindow();
}

bool Window::IsValid()
{
	return !m_failureFlag;
}

void Window::SwapBuffers()
{
	glfwSwapBuffers(m_window.get());
}

bool Window::ShouldClose()
{
	glfwWindowShouldClose(m_window.get());
}

void Window::CloseWindow()
{
	if (!m_window) { return; }
	glfwDestroyWindow(m_window.get());
}

int Window::GetBufferWidth()
{
	return m_bufferWidth;
}

int Window::GetBufferHeight()
{
	return m_bufferHeight;
}
