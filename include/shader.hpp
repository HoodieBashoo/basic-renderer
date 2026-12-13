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
	virtual ~Shader();
	void UseShader() const;
	bool IsValid() const;
	GLuint GetProgramID() const;
private:
	void CreateProgram(const std::string& vertexShaderCode, const std::string& fragmentShaderCode);
	void DeleteProgram();
	int CreateShader(int shaderType, const std::string& shaderCode);
	std::string FileToString(const std::string& filePath) const;
private:
	GLuint programID;
	GLuint vertexShaderID, fragmentShaderID;
	bool failureFlag;
};

#endif
