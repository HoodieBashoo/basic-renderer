#include "mesh.hpp"

Mesh::Mesh(GLfloat* vertices, GLuint* indices, GLint verticesCount, GLint indicesCount) :
	m_vaoID(0), m_eboID(0), m_vboID(0),
	m_indicesCount(indicesCount)
{
	glGenVertexArrays(1, &m_vaoID);
	glBindVertexArray(m_vaoID);

	glGenBuffers(1, &m_eboID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_eboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices[0]) * indicesCount, indices, GL_STATIC_DRAW);

	// Create buffer object and bind it to the buffer
	glGenBuffers(1, &m_vboID);
	glBindBuffer(GL_ARRAY_BUFFER, m_vboID);
	// Add the vertices array (aka data) to the buffer object
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices[0]) * verticesCount * 6, vertices, GL_STATIC_DRAW);

	// Specify how to interpret the data in the buffer object into a shader attribute (in this case attribute 0)
	// This says it will load 3 floats at a time (one vertex) into the attribute
	glVertexAttribPointer(0, verticesCount, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glVertexAttribPointer(1, verticesCount, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	// enable the attribute (attribute 0)
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);
}

Mesh::Mesh(Mesh&& other) noexcept :
	m_vaoID(other.m_vaoID), m_eboID(other.m_eboID), m_vboID(other.m_vboID),
	m_indicesCount(other.m_indicesCount) 
{
	other.m_vaoID = 0;
	other.m_eboID = 0;
	other.m_vboID = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
	if (this == &other) { return *this; }

	DeleteMesh();
	m_vaoID = other.m_vaoID;
	m_eboID = other.m_eboID;
	m_vboID = other.m_vboID;
	m_indicesCount = other.m_indicesCount;

	other.m_vaoID = 0;
	other.m_eboID = 0;
	other.m_vboID = 0;
	other.m_indicesCount = 0;

	return *this;
}

Mesh::~Mesh()
{
	DeleteMesh();
}

void Mesh::DrawMesh() const
{
	if (m_vaoID == 0) 
	{ 
		std::cout << "[WARNING] Attempted to draw an empty mesh" << std::endl;
		return; 
	}

	glBindVertexArray(m_vaoID);
	glDrawElements(GL_TRIANGLES, m_indicesCount, GL_UNSIGNED_INT, 0);
}

void Mesh::DeleteMesh()
{
	if (m_eboID != 0) { glDeleteBuffers(1, &m_eboID); }
	if (m_vboID != 0) { glDeleteBuffers(1, &m_vboID); }
	if (m_vaoID != 0) { glDeleteVertexArrays(1, &m_vaoID); }
}
