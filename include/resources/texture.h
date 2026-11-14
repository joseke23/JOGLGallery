#ifndef TEXTURE_H
#define TEXTURE_H
#include <glad/glad.h>

class Texture
{
public:
    Texture(unsigned char *data, GLenum textureType, GLenum slot, GLenum format);

    unsigned int getId();
};
#endif