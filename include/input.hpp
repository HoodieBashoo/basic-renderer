#ifndef input_h
#define input_h

#include <array>

#include <GLFW/glfw3.h>

#include "window.hpp"

struct Vector2
{
	double x, y;
};

// TODO: Consider if this should really be a class. Soooo much static, even the non-static functions could be static...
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
	int IsKeyPressed(int key) const;
	Vector2 GetCursorDelta() const;
private:
	static void KeyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods);
	static void CursorCallback(GLFWwindow* window, double xPosition, double yPosition);
private:
	static std::array<bool, 1024> m_keyStates;
	static Vector2 m_cursorDelta;
};

#endif
