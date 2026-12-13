#include "shader.hpp"

Shader::Shader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath) :
	programID(0),
	vertexShaderID(0), fragmentShaderID(0),
	failureFlag(false)
{
	std::string vertexShaderCode = FileToString(vertexShaderPath);
	std::string fragmentShaderCode = FileToString(fragmentShaderPath);
	CreateProgram(vertexShaderCode, fragmentShaderCode);
}

Shader::~Shader()
{
	DeleteProgram();
}

void Shader::UseShader() const
{
	if (programID == 0) { return; }
	glUseProgram(programID);
}

bool Shader::IsValid() const
{
	return !failureFlag;
}

GLuint Shader::GetProgramID() const
{
	return programID;
}

void Shader::CreateProgram(const std::string& vertexShaderCode, const std::string& fragmentShaderCode)
{
	vertexShaderID = CreateShader(GL_VERTEX_SHADER, vertexShaderCode);
	fragmentShaderID = CreateShader(GL_FRAGMENT_SHADER, fragmentShaderCode);
	if (failureFlag)
	{
		glDeleteShader(vertexShaderID);
		glDeleteShader(fragmentShaderID);
		return;
	}

	programID = glCreateProgram();
	glAttachShader(programID, vertexShaderID);
	glAttachShader(programID, fragmentShaderID);
	glLinkProgram(programID);
	glDeleteShader(vertexShaderID);
	glDeleteShader(fragmentShaderID);

	int programSucceeded;
	char infoLog[512];
	glGetProgramiv(programID, GL_LINK_STATUS, &programSucceeded);
	if (!programSucceeded)
	{
		glGetProgramInfoLog(programID, 512, NULL, infoLog);
		std::cout << "Failed to link shader program\n" << infoLog << std::endl;
		failureFlag = true;
	}
	glValidateProgram(programID);
	glGetProgramiv(programID, GL_VALIDATE_STATUS, &programSucceeded);
	if (!programSucceeded)
	{
		glGetProgramInfoLog(programID, 512, NULL, infoLog);
		std::cout << "Failed to validate shader program\n" << infoLog << std::endl;
		failureFlag = true;
	}

	if (failureFlag) { glDeleteProgram(programID); }
}

void Shader::DeleteProgram()
{
	if (programID == 0) { return; }
	glDeleteProgram(programID);
}

int Shader::CreateShader(int shaderType, const std::string& shaderCode)
{
	int shaderID;
	shaderID = glCreateShader(shaderType);

	const char* shaderCodeC = shaderCode.c_str();
	glShaderSource(shaderID, 1, &shaderCodeC, NULL);
	glCompileShader(shaderID);

	int compileSucceeded;
	char infoLog[512];
	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &compileSucceeded);
	if (!compileSucceeded)
	{
		glGetShaderInfoLog(shaderID, 512, NULL, infoLog);
		std::cout << "Failed to compile shader of type " << shaderType << "\n" << infoLog << std::endl;
		failureFlag = true;
	}

	return shaderID;
}

std::string Shader::FileToString(const std::string& filePath) const
{
	std::ifstream ifs(filePath);
	std::string content((std::istreambuf_iterator<char>(ifs)), (std::istreambuf_iterator<char>()));
	return content;
}
