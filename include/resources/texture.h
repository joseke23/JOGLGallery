#ifndef TEXTURE_H
#define TEXTURE_H
#include <glad/glad.h>

class Texture
{
private:
    unsigned int m_id;

public:
    Texture(unsigned char *data, GLenum textureType, GLenum slot, GLenum format);
    ~Texture();

    unsigned int getId();
};
#endif