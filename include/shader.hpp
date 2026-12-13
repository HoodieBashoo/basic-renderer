#ifndef shader_h
#define shader_h

#include <fstream>
#include <iostream>
#include <string>

#define GLEW_STATIC
#include <GL/glew.h>

class Shader
{
public:
	explicit Shader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath);
	Shader(const Shader& other) = delete;
	Shader(Shader&& other) = delete;
	Shader& operator=(const Shader& other) = delete;
	Shader& operator=(Shader&& other) = delete;
	virtual ~Shader();
	void UseShader() const;
	bool IsValid() const;
	GLint GetUniformID(const std::string& name);
private:
	void CreateProgram(const std::string& vertexShaderCode, const std::string& fragmentShaderCode);
	void DeleteProgram();
	int CreateShader(int shaderType, const std::string& shaderCode);
	std::string FileToString(const std::string& filePath);
private:
	GLuint m_programID;
	bool m_failureFlag;
};

#endif
