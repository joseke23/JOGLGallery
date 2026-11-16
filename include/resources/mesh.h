#ifndef MESH_H
#define MESH_H
#include <glad/glad.h>
#include <vector>

class Mesh
{
    friend class Renderer;

public:
    Mesh(std::vector<float> vertices, std::vector<unsigned int> indices);
    // Currently assumes default VAO specification
    // position attribute: 0, color attribute: 1, texture coord attribute: 2

    ~Mesh();

    Mesh(const Mesh &) = delete;
    Mesh &operator=(const Mesh &) = delete;
    Mesh(Mesh &&o) noexcept;
    Mesh &operator=(Mesh &&o) noexcept;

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