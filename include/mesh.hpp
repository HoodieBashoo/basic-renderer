#ifndef mesh_h
#define mesh_h

#define GLEW_STATIC
#include <GL/glew.h>

class Mesh
{
public:
	explicit Mesh(GLfloat* vertices, GLuint* indices, GLint verticesCount, GLint indicesCount);
	Mesh(const Mesh& other) = delete;
	Mesh(Mesh&& other) noexcept;
	Mesh& operator=(const Mesh& other) = delete;
	Mesh& operator=(Mesh&& other) noexcept;
	virtual ~Mesh();
public:
	void DrawMesh();
	void DeleteMesh();
private:
	GLuint m_vaoID, m_eboID, m_vboID;
	GLint m_indicesCount;
};

#endif
