#ifndef MESH_H
#define MESH_H

class Mesh
{
private:
    unsigned int m_vaoId;
    unsigned int m_vboId;
    unsigned int m_eboId;

public:
    Mesh(float vertices[], int indices[]);
    ~Mesh();

    // CHANGE VOID TYPE
    unsigned int getVAOId();
    // Not sure if these are needed
    unsigned int getVBOId();
    unsigned int getEBOId();
};
#endif