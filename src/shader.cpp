#include "shader.hpp"

Shader::Shader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath) :
	m_programID(0),
	m_failureFlag(false)
{
	std::string vertexShaderCode = FileToString(vertexShaderPath);
	std::string fragmentShaderCode = FileToString(fragmentShaderPath);
	if (m_failureFlag) { return; }

	CreateProgram(vertexShaderCode, fragmentShaderCode);
}

Shader::Shader(Shader&& other) noexcept :
	m_programID(other.m_programID),
	m_failureFlag(other.m_failureFlag)
{
	other.m_programID = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept
{
	if (this == &other) { return *this; }

	m_programID = other.m_programID;
	m_failureFlag = other.m_failureFlag;

	other.m_programID = 0;

	return *this;
}

Shader::~Shader()
{
	if (m_programID == 0) { return; }
	glDeleteProgram(m_programID);
}

void Shader::UseShader() const
{
	glUseProgram(m_programID);
}

bool Shader::IsValid() const
{
	return !m_failureFlag;
}

GLint Shader::GetUniformID(const std::string& uniformName)
{
	return glGetUniformLocation(m_programID, uniformName.c_str());
}

void Shader::CreateProgram(const std::string& vertexShaderCode, const std::string& fragmentShaderCode)
{
	GLuint vertexShaderID = CreateShader(GL_VERTEX_SHADER, vertexShaderCode);
	GLuint fragmentShaderID = CreateShader(GL_FRAGMENT_SHADER, fragmentShaderCode);
	if (m_failureFlag)
	{
		glDeleteShader(vertexShaderID);
		glDeleteShader(fragmentShaderID);
		return;
	}

	m_programID = glCreateProgram();
	glAttachShader(m_programID, vertexShaderID);
	glAttachShader(m_programID, fragmentShaderID);
	glLinkProgram(m_programID);
	glDeleteShader(vertexShaderID);
	glDeleteShader(fragmentShaderID);

	GLint programSucceeded;
	GLchar infoLog[512];
	glGetProgramiv(m_programID, GL_LINK_STATUS, &programSucceeded);
	if (!programSucceeded)
	{
		glGetProgramInfoLog(m_programID, 512, NULL, infoLog);
		std::cout << "[ERROR] Failed to link shader program\n" << infoLog << std::endl;
		m_failureFlag = true;
	}
	glValidateProgram(m_programID);
	glGetProgramiv(m_programID, GL_VALIDATE_STATUS, &programSucceeded);
	if (!programSucceeded)
	{
		glGetProgramInfoLog(m_programID, 512, NULL, infoLog);
		std::cout << "[ERROR] Failed to validate shader program\n" << infoLog << std::endl;
		m_failureFlag = true;
	}

	if (m_failureFlag)
	{
		glDeleteProgram(m_programID);
		m_programID = 0;
	}
}

GLuint Shader::CreateShader(int glShaderType, const std::string& shaderCode) const
{
	GLuint shaderID = glCreateShader(glShaderType);

	const char* shaderCodeC = shaderCode.c_str();
	glShaderSource(shaderID, 1, &shaderCodeC, NULL);
	glCompileShader(shaderID);

	GLint compileSucceeded;
	GLchar infoLog[512];
	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &compileSucceeded);
	if (!compileSucceeded)
	{
		glGetShaderInfoLog(shaderID, 512, NULL, infoLog);
		std::cout << "[ERROR] Failed to compile shader of type " << glShaderType << "\n" << infoLog << std::endl;
		m_failureFlag = true;
	}

	return shaderID;
}

std::string Shader::FileToString(const std::string& filePath) const
{
	std::ifstream ifs(filePath);
	if (!ifs) 
	{
		std::cout << "[ERROR] Failed to find shader file at path: " << filePath << std::endl;
		m_failureFlag = true;
		return "";
	}

	std::string content((std::istreambuf_iterator<char>(ifs)), (std::istreambuf_iterator<char>()));
	return content;
}
