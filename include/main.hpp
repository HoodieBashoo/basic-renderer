#pragma once

#include <iostream>

#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>

enum class Result;

int main();
void CreateTriangle();
Result CreateShader(GLuint& shaderID, int shaderType, const char* shaderCode);
Result CompileShaders(GLuint& shaderProgramID);
