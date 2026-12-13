#ifndef main_h
#define main_h

#include <iostream>
#include <cmath>

#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "math.hpp"
#include "shader.hpp"

#define RELATIVE "../../../"

enum class Result;

int main();
void CreateTriangle();

#endif
