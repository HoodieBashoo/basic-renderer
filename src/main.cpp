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

	CreateTriangle();


	Shader shader(vertexShaderPath, fragmentShaderPath);
	if (!shader.IsValid()) 
	{
		std::cout << "Shader compilation failed";
		glfwDestroyWindow(mainWindow);
		glfwTerminate();
		return 1;
	}
	shader.UseShader();
	glBindVertexArray(vaoID);

	GLuint modelUniformID = glGetUniformLocation(shader.GetProgramID(), "model");
	GLuint projectionUniformID = glGetUniformLocation(shader.GetProgramID(), "projection");

	float current = 0.0f;
	float currentRotation = 0.0f;
	float max = 0.5f;
	float increment = 0.0005f;

	while (!glfwWindowShouldClose(mainWindow))
	{
		glfwPollEvents();

		glClearColor(52.0f / 255.0f, 69.0f / 255.0f, 76.0f / 255.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		float currentPosition = std::sin(current) * max;
		float currentScale = ((std::sin(current + 1) / 2) + 1) * max;

		glm::mat4 model(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, -5.0f));
		//model = glm::rotate(model, skl::DegToRad(currentRotation), glm::vec3(0.0f, 0.0f, 1.0f));
		//model = glm::rotate(model, skl::DegToRad(currentRotation * 2), glm::vec3(1.0f, 1.0f, 0.0f));
		model = glm::rotate(model, skl::DegToRad(currentRotation), glm::vec3(0.0f, 1.0f, 0.0f));
		//model = glm::scale(model, glm::vec3(currentScale, currentScale, 1.0f));
		//model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelUniformID, 1, GL_FALSE, glm::value_ptr(model));

		glm::mat4 projection = glm::perspective(45.0f, static_cast<GLfloat>(bufferWidth) / static_cast<GLfloat>(bufferHeight), 0.1f, 100.0f);
		glUniformMatrix4fv(projectionUniformID, 1, GL_FALSE, glm::value_ptr(projection));

		glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(mainWindow);

		current += increment;
		currentRotation += increment * 50;
	}

	glfwDestroyWindow(mainWindow);
	glfwTerminate();
	return 0;
}

void CreateTriangle()
{
	// define triangle vertices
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


	// Create vertex array object and bind it
	// This is essentially a configuration object for any subsequent buffer objects. Rather than 
	//	configuring each buffer object individually, it applies any config to all buffer objects bound while this VAO is bound.
	glGenVertexArrays(1, &vaoID);
	glBindVertexArray(vaoID);

	glGenBuffers(1, &eboID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// Create buffer object and bind it to the buffer
	glGenBuffers(1, &vboID);
	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	// Add the vertices array (aka data) to the buffer object
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// Specify how to interpret the data in the buffer object into a shader attribute (in this case attribute 0)
	// This says it will load 3 floats at a time (one vertex) into the attribute
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	// enable the attribute (attribute 0)
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	/*// disconnect the vbo
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	// disconnect the vao
	glBindVertexArray(0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); */
}
