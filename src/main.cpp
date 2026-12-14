#include "main.hpp"

const GLint c_width = 800;
const GLint c_height = 600;

GLuint vaoID, vboID, eboID;

const char* vertexShaderPath = RELATIVE"shaders/primary.vert";
const char* fragmentShaderPath = RELATIVE"shaders/primary.frag";

int main()
{
	// GLFW Setup
	if (!glfwInit())
	{
		std::cout << "GLFW initialization failed";
		glfwTerminate();
		return 1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	GLFWwindow* mainWindow = glfwCreateWindow(c_width, c_height, "Test Window", NULL, NULL);
	if (!mainWindow)
	{
		std::cout << "GLFW window creation failed";
		glfwTerminate();
		return 1;
	}

	// GLEW Setup
	int bufferWidth, bufferHeight;
	glfwGetFramebufferSize(mainWindow, &bufferWidth, &bufferHeight);

	glfwMakeContextCurrent(mainWindow);

	glewExperimental = GL_TRUE;

	if (glewInit() != GLEW_OK)
	{
		std::cout << "GLEW initialization failed";
		glfwDestroyWindow(mainWindow);
		glfwTerminate();
		return 1;
	}

	// Visuals
	glViewport(0, 0, bufferWidth, bufferHeight);
	glEnable(GL_DEPTH_TEST);
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	Shader shader(vertexShaderPath, fragmentShaderPath);
	if (!shader.IsValid()) 
	{
		std::cout << "Shader compilation failed";
		glfwDestroyWindow(mainWindow);
		glfwTerminate();
		return 1;
	}
	shader.UseShader();
	GLint modelUniformID = shader.GetUniformID("model");
	GLint projectionUniformID = shader.GetUniformID("projection");

	std::unique_ptr<Mesh> triangleMesh = CreateTriangle();

	float currentRotation = 0.0f;
	float increment = 0.0005f;
	
	while (!glfwWindowShouldClose(mainWindow))
	{
		glfwPollEvents();

		glClearColor(52.0f / 255.0f, 69.0f / 255.0f, 76.0f / 255.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glm::mat4 model(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, -5.0f));
		//model = glm::rotate(model, skl::DegToRad(currentRotation), glm::vec3(0.0f, 0.0f, 1.0f));
		//model = glm::rotate(model, skl::DegToRad(currentRotation * 2), glm::vec3(1.0f, 1.0f, 0.0f));
		model = glm::rotate(model, skl::DegToRad(currentRotation), glm::vec3(0.0f, 1.0f, 0.0f));
		glUniformMatrix4fv(modelUniformID, 1, GL_FALSE, glm::value_ptr(model));

		glm::mat4 projection = glm::perspective(45.0f, static_cast<GLfloat>(bufferWidth) / static_cast<GLfloat>(bufferHeight), 0.1f, 100.0f);
		glUniformMatrix4fv(projectionUniformID, 1, GL_FALSE, glm::value_ptr(projection));

		triangleMesh->DrawMesh();

		glfwSwapBuffers(mainWindow);

		currentRotation += increment * 50;
	}

	glfwDestroyWindow(mainWindow);
	glfwTerminate();
	return 0;
}

std::unique_ptr<Mesh> CreateTriangle()
{
	GLfloat vertices[] = {
		0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
		1.0f, -1.0f, 0.5f, 0.0f, 1.0f, 0.0f,
		-1.0f, -1.0f, 0.5f, 0.0f, 0.0f, 1.0f,
		0.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f
	};
	GLuint indices[] = {
		0, 1, 2,
		0, 1, 3,
		0, 2, 3,
		1, 2, 3
	};

	GLint verticesCount = sizeof(vertices) / sizeof(vertices[0]) / 6;
	GLint indicesCount = sizeof(indices) / sizeof(indices[0]);

	std::unique_ptr<Mesh> triangleMesh = std::make_unique<Mesh>(Mesh(vertices, indices, verticesCount, indicesCount));
	return triangleMesh;
}
