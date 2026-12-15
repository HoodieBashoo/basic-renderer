#ifndef window_h
#define window_h

#include <iostream>
#include <memory>
#include <string>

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
	bool IsValid();
	void SwapBuffers();
	bool ShouldClose();
	void CloseWindow();
	int GetBufferWidth();
	int GetBufferHeight();
private:
	std::unique_ptr<GLFWwindow> m_window;
	int m_bufferWidth, m_bufferHeight;
	bool m_failureFlag;
};

#endif
