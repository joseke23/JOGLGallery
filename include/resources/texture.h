#ifndef TEXTURE_H
#define TEXTURE_H
#include <glad/glad.h>

class Texture
{
    friend class Renderer;
    friend class Shader;

private:
    unsigned int m_id;

    int m_width;
    int m_height;

public:
    // About 90% sure that texture needs like, a bunch more params
    Texture(unsigned char *data, int width, int height, int channels, GLenum wrapMode, GLenum pixelType = GL_UNSIGNED_BYTE);
    ~Texture();

    Texture(const Texture &) = delete;
    Texture &operator=(const Texture &) = delete;
    Texture(Texture &&o) noexcept;
    Texture &operator=(Texture &&o) noexcept;

protected:
    void bindToUnit(int unit) const;
};
#endif