#ifndef mesh_h
#define mesh_h

#include <iostream>

#define GLEW_STATIC
#include <GL/glew.h>

class Mesh final
{
public:
	explicit Mesh(GLfloat* vertices, GLuint* indices, GLint verticesCount, GLint indicesCount);
	Mesh(const Mesh& other) = delete;
	Mesh(Mesh&& other) noexcept;
	Mesh& operator=(const Mesh& other) = delete;
	Mesh& operator=(Mesh&& other) noexcept;
	~Mesh();
public:
	void DrawMesh() const;
	void DeleteMesh();
private:
	GLuint m_vaoID, m_eboID, m_vboID;
	GLint m_indicesCount;
};

#endif
