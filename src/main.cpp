#include "main.hpp"

enum class Result { SUCCESS, FAILURE };

const GLint c_width = 800;
const GLint c_height = 600;

GLuint vaoID, vboID;

const char* vertexShaderCode = "											  \n\
#version 330                                                                  \n\
                                                                              \n\
layout (location = 0) in vec3 pos;											  \n\
layout (location = 1) in vec3 colour;\n\
\n\
out vec3 vertexColour;\n\
                                                                              \n\
void main()                                                                   \n\
{                                                                             \n\
    gl_Position = vec4(0.4 * pos.x, 0.4 * pos.y, pos.z, 1.0);				  \n\
	vertexColour = colour;\n\
}";

const char* fragmentShaderCode = "										  \n\
#version 330                                                                  \n\
\n\
in vec3 vertexColour;                                                                              \n\
out vec4 colour;                                                              \n\
                                                                              \n\
void main()                                                                   \n\
{                                                                             \n\
    colour = vec4(vertexColour, 1.0f);                                        \n\
}";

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

	CreateTriangle();

	GLuint shaderProgramID;
	Result compileResult = CompileShaders(shaderProgramID);
	if (compileResult == Result::FAILURE) 
	{
		std::cout << "Shader compilation failed";
		glfwDestroyWindow(mainWindow);
		glfwTerminate();
		return 1;
	}
	glUseProgram(shaderProgramID);
	glBindVertexArray(vaoID);

	while (!glfwWindowShouldClose(mainWindow))
	{
		glfwPollEvents();

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glDrawArrays(GL_TRIANGLES, 0, 3);

		glfwSwapBuffers(mainWindow);
	}

	return 0;
}

static void CreateTriangle()
{
	// define triangle vertices
	GLfloat vertices[] = {
		0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
		1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
		-1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f
	};

	// Create vertex array object and bind it
	// This is essentially a configuration object for any subsequent buffer objects. Rather than 
	//	configuring each buffer object individually, it applies any config to all buffer objects bound while this VAO is bound.
	glGenVertexArrays(1, &vaoID);
	glBindVertexArray(vaoID);

	// Create buffer object and bind it to the buffer
	glGenBuffers(1, &vboID);
	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	// Add the vertices array (aka data) to the buffer object
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// Specify how to interpret the data in the buffer object into a shader attribute (in this case attribute 0)
	// This says it will load 3 floats at a time (one vertex) into the attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	// enable the attribute (attribute 0)
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	// disconnect the vbo
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	// disconnect the vao
	glBindVertexArray(0);
}

static Result CreateShader(GLuint& shaderID, int shaderType, const char* shaderCode)
{
	shaderID = glCreateShader(shaderType);
	glShaderSource(shaderID, 1, &shaderCode, NULL);
	glCompileShader(shaderID);

	int compileSucceeded;
	char infoLog[512];
	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &compileSucceeded);
	if (!compileSucceeded)
	{
		glGetShaderInfoLog(shaderID, 512, NULL, infoLog);
		std::cout << "Failed to compile shader of type " << shaderType << "\n" << infoLog << std::endl;
		return Result::FAILURE;
	}

	return Result::SUCCESS;
}

static Result CompileShaders(GLuint& shaderProgramID)
{
	GLuint vertexShaderID, fragmentShaderID;

	Result creationResult;
	creationResult = CreateShader(vertexShaderID, GL_VERTEX_SHADER, vertexShaderCode);
	if (creationResult == Result::FAILURE) { return Result::FAILURE; }
	creationResult = CreateShader(fragmentShaderID, GL_FRAGMENT_SHADER, fragmentShaderCode);
	if (creationResult == Result::FAILURE) { return Result::FAILURE; }

	shaderProgramID = glCreateProgram();
	glAttachShader(shaderProgramID, vertexShaderID);
	glAttachShader(shaderProgramID, fragmentShaderID);
	glLinkProgram(shaderProgramID);
	glDeleteShader(vertexShaderID);
	glDeleteShader(fragmentShaderID);

	int programSucceeded;
	char infoLog[512];
	glGetProgramiv(shaderProgramID, GL_LINK_STATUS, &programSucceeded);
	if (!programSucceeded)
	{
		glGetProgramInfoLog(shaderProgramID, 512, NULL, infoLog);
		std::cout << "Failed to link shader program\n" << infoLog << std::endl;
		return Result::FAILURE;
	}
	glValidateProgram(shaderProgramID);
	glGetProgramiv(shaderProgramID, GL_VALIDATE_STATUS, &programSucceeded);
	if (!programSucceeded)
	{
		glGetProgramInfoLog(shaderProgramID, 512, NULL, infoLog);
		std::cout << "Failed to validate shader program\n" << infoLog << std::endl;
		return Result::FAILURE;
	}

	glUseProgram(shaderProgramID);
	return Result::SUCCESS;
}
