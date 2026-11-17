#include "mesh.h"

#include <iostream>

Mesh::Mesh(std::vector<float> vertices, std::vector<unsigned int> indices)
{
	// Practically copied from Joey de Vries' LearnOpenGL.com tutorial
	glGenVertexArrays(1, &m_vaoId);
	glGenBuffers(1, &m_vboId);
	glGenBuffers(1, &m_eboId);

	glBindVertexArray(m_vaoId);
	glBindBuffer(GL_ARRAY_BUFFER, m_vboId);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices[0]) * vertices.size(), vertices.data(), GL_STATIC_DRAW);
	m_indexCount = indices.size();

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_eboId);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices[0]) * indices.size(), indices.data(), GL_STATIC_DRAW);

	// position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
	glEnableVertexAttribArray(0);
	// normal attribute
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
	// std::cout << "Drawing mesh with VAO ID: " << m_vaoId << " and index count: " << m_indexCount << std::endl;
	glBindVertexArray(m_vaoId);
	glDrawElements(drawMode, m_indexCount, GL_UNSIGNED_INT, 0);
}

Mesh::Mesh(Mesh &&o) noexcept
	: m_vaoId(o.m_vaoId), m_vboId(o.m_vboId), m_eboId(o.m_eboId), m_indexCount(o.m_indexCount)
{
	o.m_vaoId = 0;
	o.m_vboId = 0;
	o.m_eboId = 0;
	o.m_indexCount = 0;
}