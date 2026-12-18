#ifndef input_h
#define input_h

#include <array>

#include <GLFW/glfw3.h>

#include "window.hpp"

class Input final
{
public:
	Input() = default;
	Input(const Input& other) = delete;
	Input(Input&& other) = delete;
	Input& operator=(const Input& other) = delete;
	Input& operator=(Input&& other) = delete;
	~Input() = default;
public:
	void RegisterWindow(const Window& window);
	int GetKeyState(int key) const;
private:
	static void KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods);
private:
	std::array<int, 1024> m_keyStates;
};

#endif
