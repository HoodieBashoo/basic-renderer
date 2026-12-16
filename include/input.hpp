#ifndef input_h
#define input_h

#include <array>

#include <GLFW/glfw3.h>

class Input final
{
public:
	explicit Input(GLFWwindow* window);
	Input(const Input& other) = delete;
	Input(Input&& other) = delete;
	Input& operator=(const Input& other) = delete;
	Input& operator=(Input&& other) = delete;
	~Input() = default;
public:
	int GetKeyState(int key) const;
private:
	GLFWwindow* m_window;
	std::array<int, 1024> m_keyStates;
};

#endif
