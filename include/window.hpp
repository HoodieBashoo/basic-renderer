#ifndef window_h
#define window_h

#include <iostream>
#include <memory>
#include <string>

#include <GLFW/glfw3.h>

#include "input.hpp"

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
	const std::shared_ptr<const Input> GetInputHandler() const;
private:
	GLFWwindow* m_window;
	std::shared_ptr<Input> m_inputHandler;
	int m_bufferWidth, m_bufferHeight;
	mutable bool m_failureFlag;
};

#endif
