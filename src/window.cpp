#include "window.hpp"

Window::Window(const std::string& windowName, int width, int height) :
	m_window(nullptr),
	m_inputHandler(nullptr),
	m_bufferWidth(0), m_bufferHeight(0),
	m_failureFlag(false)
{
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	m_window = glfwCreateWindow(width, height, windowName.c_str(), NULL, NULL);
	if (!m_window)
	{
		std::cout << "Failed to create window: " << windowName << " | Width: " << width << " Height: " << height << std::endl;
		m_failureFlag = true;
	}
	glfwMakeContextCurrent(m_window);
	glfwGetFramebufferSize(m_window, &m_bufferWidth, &m_bufferHeight);

	m_inputHandler = std::make_shared<Input>(Input(m_window));
}

Window::Window(Window&& other) noexcept :
	m_window(other.m_window),
	m_bufferWidth(other.m_bufferWidth), m_bufferHeight(other.m_bufferHeight),
	m_failureFlag(other.m_failureFlag)
{
	other.m_window = nullptr;
}

Window& Window::operator=(Window&& other) noexcept
{
	if (this == &other) { return *this; }

	CloseWindow();
	m_window = other.m_window;
	m_bufferWidth = other.m_bufferWidth;
	m_bufferHeight = other.m_bufferHeight;
	m_failureFlag = other.m_failureFlag;

	other.m_window = nullptr;

	return *this;
}

Window::~Window()
{
	CloseWindow();
}

bool Window::IsValid() const
{
	return !m_failureFlag;
}

void Window::SwapBuffers()
{
	glfwSwapBuffers(m_window);
}

bool Window::ShouldClose() const
{
	return glfwWindowShouldClose(m_window);
}

void Window::CloseWindow()
{
	if (!m_window) { return; }
	glfwDestroyWindow(m_window);
}

int Window::GetBufferWidth() const
{
	return m_bufferWidth;
}

int Window::GetBufferHeight() const
{
	return m_bufferHeight;
}

const std::shared_ptr<const Input> Window::GetInputHandler() const
{
	return m_inputHandler;
}
