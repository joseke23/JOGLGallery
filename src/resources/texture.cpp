#include "texture.h"

Texture::Texture(unsigned char *data, int width, int height, int channels, GLenum wrapMode, GLenum pixelType)
	: m_width(width), m_height(height)
{

	int internalFormat = 0;
	int pixelFormat = 0;
	switch (channels)
	{
	case 1:
		internalFormat = GL_R8;
		pixelFormat = GL_RED;
		break;
	case 2:
		internalFormat = GL_RG8;
		pixelFormat = GL_RG;
		break;
	case 3:
		internalFormat = GL_RGB8;
		pixelFormat = GL_RGB;
		break;
	case 4:
		internalFormat = GL_RGBA8;
		pixelFormat = GL_RGBA;
		break;
	default:
		internalFormat = GL_RGBA8;
		pixelFormat = GL_RGBA;
		break;
	}
	glGenTextures(1, &m_id);

	glBindTexture(GL_TEXTURE_2D, m_id);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, pixelFormat, pixelType, data);
	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, 0);
}

Texture::~Texture()
{
	glDeleteTextures(1, &m_id);
}

void Texture::bindToUnit(int unit) const
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(GL_TEXTURE_2D, m_id);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

Texture::Texture(Texture &&o) noexcept
	: m_id(o.m_id), m_width(o.m_width), m_height(o.m_height)
{
	o.m_id = 0;
	o.m_width = 0;
	o.m_height = 0;
}