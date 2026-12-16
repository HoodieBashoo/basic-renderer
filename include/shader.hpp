#ifndef shader_h
#define shader_h

#include <fstream>
#include <iostream>
#include <string>

#define GLEW_STATIC
#include <GL/glew.h>

class Shader final
{
public:
	explicit Shader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath);
	Shader(const Shader& other) = delete;
	Shader(Shader&& other) noexcept;
	Shader& operator=(const Shader& other) = delete;
	Shader& operator=(Shader&& other) noexcept;
	~Shader();
public:
	void UseShader() const;
	bool IsValid() const;
	GLint GetUniformID(const std::string& name);
private:
	void CreateProgram(const std::string& vertexShaderCode, const std::string& fragmentShaderCode);
	GLuint CreateShader(int glShaderType, const std::string& shaderCode) const;
	std::string FileToString(const std::string& filePath) const;
private:
	GLuint m_programID;
	mutable bool m_failureFlag;
};

#endif
