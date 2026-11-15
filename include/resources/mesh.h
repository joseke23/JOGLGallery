#ifndef MESH_H
#define MESH_H
#include <glad/glad.h>

class Mesh
{
    friend class Renderer;

public:
    Mesh(float vertices[], int indices[]);
    // Currently assumes default VAO specification
    // position attribute: 0, color attribute: 1, texture coord attribute: 2

    ~Mesh();

protected:
    // Ways to protect the IDs?
    unsigned int m_vaoId;
    unsigned int m_vboId;
    unsigned int m_eboId;
    unsigned int m_indexCount;
    // Always draws the full object
    void draw(int drawMode) const;
};
#endif