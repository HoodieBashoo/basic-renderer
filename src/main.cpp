#include "main.hpp"

std::unique_ptr<Window> mainWindow;
const GLint c_width = 800;
const GLint c_height = 600;

std::unique_ptr<Input> inputHandler;

std::unique_ptr<Shader> primaryShader;
const char* vertexShaderPath = RELATIVE"shaders/primary.vert";
const char* fragmentShaderPath = RELATIVE"shaders/primary.frag";
GLint modelUniformID, projectionUniformID;

std::unique_ptr<Mesh> triangleMesh;

int main()
{
	if (!glfwInit())
	{
		std::cout << "[ERROR] GLFW initialization failed";
		glfwTerminate();
		return 1;
	}

	mainWindow = std::make_unique<Window>("CRAZY TRIANGLE", c_width, c_height);
	if (!mainWindow->IsValid())
	{
		glfwTerminate();
		return 1;
	}

	inputHandler = std::make_unique<Input>();
	inputHandler->RegisterWindow(*mainWindow);

	glewExperimental = GL_TRUE;
	if (glewInit() != GLEW_OK)
	{
		std::cout << "[ERROR] GLEW initialization failed";
		mainWindow->CloseWindow();
		glfwTerminate();
		return 1;
	}

	// Visuals
	glViewport(0, 0, mainWindow->GetBufferWidth(), mainWindow->GetBufferHeight());
	glEnable(GL_DEPTH_TEST);

	bool succeeded = CreateShader();
	if (!succeeded)
	{ 
		mainWindow->CloseWindow();
		glfwTerminate(); 
		return 1; 
	}
	CreateTriangle();

	float currentRotation = 0.0f;
	float increment = 0.0005f;
	while (!mainWindow->ShouldClose())
	{
		DrawFrame(currentRotation, increment);
	}

	mainWindow->CloseWindow();
	glfwTerminate();
	return 0;
}

bool CreateShader()
{
	primaryShader = std::make_unique<Shader>(vertexShaderPath, fragmentShaderPath);
	if (!primaryShader->IsValid()) { return false; }

	primaryShader->UseShader();
	modelUniformID = primaryShader->GetUniformID("model");
	projectionUniformID = primaryShader->GetUniformID("projection");

	return true;
}

void CreateTriangle()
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

	triangleMesh = std::make_unique<Mesh>(vertices, indices, verticesCount, indicesCount);
}

void DrawFrame(float& currentRotation, float increment)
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

	glm::mat4 projection = glm::perspective(45.0f, static_cast<GLfloat>(mainWindow->GetBufferWidth()) / static_cast<GLfloat>(mainWindow->GetBufferHeight()), 0.1f, 100.0f);
	glUniformMatrix4fv(projectionUniformID, 1, GL_FALSE, glm::value_ptr(projection));

	triangleMesh->DrawMesh();

	mainWindow->SwapBuffers();

	currentRotation += increment * 50;
}
