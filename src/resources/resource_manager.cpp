#include "resource_manager.h"

ResourceManager::ResourceManager(std::string assetPath)
{
	m_vertexShaderPath = fs::path(assetPath) / "shaders" / "vertex";
	m_fragmentShaderPath = fs::path(assetPath) / "shaders" / "fragment";
	m_texturePath = fs::path(assetPath) / "textures";
	m_materialPath = fs::path(assetPath) / "materials";
}

Shader ResourceManager::loadShader(const std::string &shaderFilename)
{
	// TODO
}

Texture ResourceManager::loadTexture(const std::string &textureFilename)
{
	// Pretty sure the textures need to be updated
	if (m_textures.find(textureFilename) != m_textures.end())
	{
		return m_textures.at(textureFilename);
	}
	unsigned char *data = nullptr; // Placeholder for actual texture data loading
	int width, height, nrChannels;
	for (const fs::directory_entry &entry : fs::directory_iterator(m_texturePath))
	{
		if (entry.is_regular_file() && entry.path().filename() == textureFilename)
		{
			data = stbi_load(entry.path().string().c_str(), &width, &height, &nrChannels, 0);
			if (!data)
			{
				std::cerr << "Failed to load texture: " << entry.path() << std::endl;
				return Texture(nullptr, GL_TEXTURE_2D, 0, GL_RGB); // Placeholder
			}
			// Assuming the texture is 2D and using GL_RGB format for simplicity
			m_textures[textureFilename] = Texture(data, GL_TEXTURE_2D, 0, GL_RGB);
			stbi_image_free(data);
			return m_textures.at(textureFilename);
		}
	}
}

Mesh ResourceManager::createSphereMesh(float radius, int sectorCount, int stackCount)
{
	// TODO
}

Mesh ResourceManager::createCubeMesh(float size)
{
	// TODO
}

const Shader *ResourceManager::getShader(const std::string &shaderName)
{
	// TODO
}

const Texture *ResourceManager::getTexture(const std::string &textureName)
{
	// TODO
}

const Mesh *ResourceManager::getMesh(const std::string &meshName)
{
	// TODO
}

const Material *ResourceManager::getMaterial(const std::string &materialName)
{
	if (m_materials.find(materialName) != m_materials.end())
	{
		return &m_materials.at(materialName);
	}
	const Shader *shader = nullptr;
	std::map<std::string, UniformValue> uniformBindings;

	// Directory handling loop
	for (const fs::directory_entry &entry : fs::directory_iterator(m_materialPath))
	{
		if (entry.is_regular_file() && entry.path().filename() == materialName)
		{
			std::ifstream file(entry.path());
			if (!file.is_open())
			{
				std::cerr << "Failed to open material file: " << entry.path() << std::endl;
				return nullptr;
			}

			std::string line;
			// Filehandling loop
			while (std::getline(file, line))
			{
				std::istringstream iss(line);
				std::string key;
				if (std::getline(iss, key, ':'))
				{
					std::string value;
					if (std::getline(iss, value))
					{
						if (key == "shader")
						{
							shader = getShader(value);
							if (!shader)
							{
								std::cerr << "Shader " << value << " not found for material: " << materialName << std::endl;
								return nullptr;
							}
						}
						else
						{
							if (value.find('"') != std::string::npos)
							{

								const Texture *texture = getTexture(value.substr(1, value.size() - 2));
								if (!texture)
								{
									std::cerr << "Texture " << value.substr(1, value.size() - 2) << " not found for material: " << materialName << std::endl;
									return nullptr;
								}
								uniformBindings[key] = texture;
							}
							else if (value.find(',') != std::string::npos)
							{
								// Uniform handling for vec2, vec3, vec4, mat4
								std::istringstream valueStream(value);
								std::vector<float> values;
								std::string component;
								while (std::getline(valueStream, component, ','))
								{
									values.push_back(std::stof(component));
								}

								switch (values.size())
								{
								case 2:
									uniformBindings[key] = glm::vec2(values[0], values[1]);
									break;
								case 3:
									uniformBindings[key] = glm::vec3(values[0], values[1], values[2]);
									break;
								case 4:
									uniformBindings[key] = glm::vec4(values[0], values[1], values[2], values[3]);
									break;
								case 16:
									uniformBindings[key] = glm::mat4(values[0], values[1], values[2], values[3],
																	 values[4], values[5], values[6], values[7],
																	 values[8], values[9], values[10], values[11],
																	 values[12], values[13], values[14], values[15]);
									break;
								default:
									std::cerr << "Invalid number of components for uniform: " << key << "with value: " << value << std::endl;
									break;
								}
							}
							else if (value.find('.') != std::string::npos)
							{
								// Uniform handling for float
								uniformBindings[key] = std::stof(value);
							}
							else
							{
								// Uniform handling for int
								uniformBindings[key] = std::stoi(value);
							}
						}
					}
				}
			}
			m_materials[materialName] = Material(shader, uniformBindings);
			return &m_materials.at(materialName);
		}
	}
}