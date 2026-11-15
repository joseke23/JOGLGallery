#ifndef TEXTURE_H
#define TEXTURE_H
#include <glad/glad.h>

class Texture
{
    friend class Renderer;

private:
    unsigned int m_id;

public:
    Texture(unsigned char *data, GLenum textureType, GLenum slot, GLenum format);
    ~Texture();

protected:
    void bind() const;
};
#endif