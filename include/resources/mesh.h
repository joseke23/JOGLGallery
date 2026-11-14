#ifndef MESH_H
#define MESH_H

class Mesh
{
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