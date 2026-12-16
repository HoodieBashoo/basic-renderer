#include <GLFW/glfw3.h>

class Input final
{
public:
	explicit Input(GLFWwindow* window);
	Input(const Input& other) = delete;
	Input(Input&& other) noexcept;
	Input& operator=(const Input& other) = delete;
	Input& operator=(Input&& other) noexcept;
	~Input();
private:
	GLFWwindow* m_window;
};