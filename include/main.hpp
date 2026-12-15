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
#include "mesh.hpp"
#include "shader.hpp"
#include "window.hpp"

#define RELATIVE "../../../"

int main();
std::unique_ptr<Mesh> CreateTriangle();

#endif
