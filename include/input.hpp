#ifndef input_h
#define input_h

#include <array>

#include <GLFW/glfw3.h>

#include "window.hpp"

class Input final
{
public:
	explicit Input(const Window& window);
	Input(const Input& other) = delete;
	Input(Input&& other) = delete;
	Input& operator=(const Input& other) = delete;
	Input& operator=(Input&& other) = delete;
	~Input() = default;
public:
	static void KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods);
	int GetKeyState(int key) const;
private:
	std::array<int, 1024> m_keyStates;
};

#endif
