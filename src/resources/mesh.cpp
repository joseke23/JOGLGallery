#include "mesh.h"

Mesh::Mesh(float vertices[], int indices[])
{
	// Practically copied from Joey de Vries' LearnOpenGL.com tutorial
	glGenVertexArrays(1, &m_vaoId);
	glGenBuffers(1, &m_vboId);
	glGenBuffers(1, &m_eboId);

	glBindVertexArray(m_vaoId);
	glBindBuffer(GL_ARRAY_BUFFER, m_vboId);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_eboId);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
	glEnableVertexAttribArray(0);
	// color attribute
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	// texture coord attribute
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
}

Mesh::~Mesh()
{
	glDeleteVertexArrays(1, &m_vaoId);
	glDeleteBuffers(1, &m_vboId);
	glDeleteBuffers(1, &m_eboId);
}

void Mesh::draw(int drawMode) const
{
	glBindVertexArray(m_vaoId);
	glDrawElements(drawMode, m_indexCount, GL_UNSIGNED_INT, 0);
}
