#version 330

uniform mat4 model;
uniform mat4 projection;

layout (location = 0) in vec3 pos;
layout (location = 1) in vec3 colour;

out vec3 vertexColour;

void main()
{
    gl_Position = projection * model * vec4(pos, 1.0);
	vertexColour = colour;
}
