#ifndef window_h
#define window_h

#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

#include <GLFW/glfw3.h>

class Window final
{
public:
	explicit Window(const std::string& windowName, int width, int height);
	Window(const Window& other) = delete;
	Window(Window&& other) noexcept;
	Window& operator=(const Window& other) = delete;
	Window& operator=(Window&& other) noexcept;
	~Window();
public:
	bool IsValid() const;
	void SwapBuffers();
	bool ShouldClose() const;
	void CloseWindow();
	int GetBufferWidth() const;
	int GetBufferHeight() const;
public:
	static Window* const GetAssociatedWindow(GLFWwindow* glfwWindow);
private:
	GLFWwindow* m_window;
	int m_bufferWidth, m_bufferHeight;
	mutable bool m_failureFlag;
private:
	static std::unordered_map<GLFWwindow*, Window*> m_windowAssociations;
private:
	friend class Input;
};

#endif
