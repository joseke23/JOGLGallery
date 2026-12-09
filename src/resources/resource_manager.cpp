#include "resource_manager.h"
const std::map<std::string, int> TEX_WRAP_MODES = {
	{"grassHill", GL_CLAMP_TO_EDGE},
	{"grassSmall", GL_CLAMP_TO_EDGE},
	{"grassSmall2", GL_CLAMP_TO_EDGE},
};

ResourceManager::ResourceManager(std::string assetPath)
{
	m_shaderPath = fs::current_path() / fs::path(assetPath) / "shaders";
	m_vertexShaderPath = fs::current_path() / fs::path(assetPath) / "shaders" / "vertex";
	m_fragmentShaderPath = fs::current_path() / fs::path(assetPath) / "shaders" / "fragment";
	m_texturePath = fs::current_path() / fs::path(assetPath) / "textures";
	m_materialPath = fs::current_path() / fs::path(assetPath) / "materials";
}

Mesh ResourceManager::createSphereMesh(float radius, int sectorCount, int stackCount)
{
	int step = 8;
	std::vector<float> vertices((sectorCount + 2) * (stackCount + 1) * step);
	std::vector<unsigned int> indices((sectorCount + 2) * (stackCount + 1) * 6);
	for (int i = 0; i <= stackCount; ++i)
	{
		float stackAngle = glm::pi<float>() / 2 - i * glm::pi<float>() / stackCount; // from pi/2 to -pi/2
		float xy = radius * cosf(stackAngle);										 // r * cos(u)
		float z = radius * sinf(stackAngle);										 // r * sin(u)

		for (int j = 0; j <= sectorCount + 1; ++j)
		{
			float sectorAngle = j * 2 * glm::pi<float>() / sectorCount; // from 0 to 2pi

			// Pos
			float x = xy * cosf(sectorAngle); // r * cos(u) * cos(v)
			float y = xy * sinf(sectorAngle); // r * cos(u) * sin(v)
			vertices[(i * (sectorCount + 1) + j) * step + 0] = x;
			vertices[(i * (sectorCount + 1) + j) * step + 1] = y;
			vertices[(i * (sectorCount + 1) + j) * step + 2] = z;

			// Normal
			vertices[(i * (sectorCount + 1) + j) * step + 3] = x / radius;
			vertices[(i * (sectorCount + 1) + j) * step + 4] = y / radius;
			vertices[(i * (sectorCount + 1) + j) * step + 5] = z / radius;

			// UV
			vertices[(i * (sectorCount + 1) + j) * step + 6] = (float)j / sectorCount;
			vertices[(i * (sectorCount + 1) + j) * step + 7] = (float)i / stackCount;
		}
	}
	int base = 0;
	for (int j = 0; j < stackCount + 1; ++j)
	{
		for (int i = 0; i < sectorCount + 2; ++i)
		{
			base = j * (sectorCount) * 6;
			indices[base + i * 6 + 0] = j * sectorCount + i;
			indices[base + i * 6 + 1] = j * sectorCount + i + 1;
			indices[base + i * 6 + 2] = (j + 1) * sectorCount + i + 1;
			indices[base + i * 6 + 3] = j * sectorCount + i;
			indices[base + i * 6 + 4] = (j + 1) * sectorCount + i + 1;
			indices[base + i * 6 + 5] = (j + 1) * sectorCount + i;
		}
	}
	return Mesh(vertices, indices);
}

Mesh ResourceManager::createCubeMesh(float size)
{
	std::vector<float> vertices = {
		// x,y,z, nx,ny,nz, s,t
		-0.5f, -0.5f, -0.5f, -1, 0, 0, 0.0f, 0.0f, // 0
		-0.5f, -0.5f, 0.5f, -1, 0, 0, 1.0f, 0.0f,  // 1
		-0.5f, 0.5f, -0.5f, -1, 0, 0, 0.0f, 1.0f,  // 2
		-0.5f, 0.5f, 0.5f, -1, 0, 0, 1.0f, 1.0f,   // 3
		0.5f, -0.5f, -0.5f, 1, 0, 0, 1.0f, 0.0f,   // 4
		0.5f, -0.5f, 0.5f, 1, 0, 0, 0.0f, 0.0f,	   // 5
		0.5f, 0.5f, -0.5f, 1, 0, 0, 1.0f, 1.0f,	   // 6
		0.5f, 0.5f, 0.5f, 1, 0, 0, 0.0f, 1.0f,	   // 7

		-0.5f, -0.5f, -0.5f, 0, 0, -1, 1.0f, 0.0f, // 8
		-0.5f, -0.5f, 0.5f, 0, 0, 1, 0.0f, 0.0f,   // 9
		-0.5f, 0.5f, -0.5f, 0, 0, -1, 1.0f, 1.0f,  // 10
		-0.5f, 0.5f, 0.5f, 0, 0, 1, 0.0f, 1.0f,	   // 11
		0.5f, -0.5f, -0.5f, 0, 0, -1, 0.0f, 0.0f,  // 12
		0.5f, -0.5f, 0.5f, 0, 0, 1, 1.0f, 0.0f,	   // 13
		0.5f, 0.5f, -0.5f, 0, 0, -1, 0.0f, 1.0f,   // 14
		0.5f, 0.5f, 0.5f, 0, 0, 1, 1.0f, 1.0f,	   // 15

		-0.5f, -0.5f, -0.5f, 0, -1, 0, 0.0f, 0.0f, // 16
		-0.5f, -0.5f, 0.5f, 0, -1, 0, 0.0f, 1.0f,  // 17
		-0.5f, 0.5f, -0.5f, 0, 1, 0, 0.0f, 1.0f,   // 18
		-0.5f, 0.5f, 0.5f, 0, 1, 0, 0.0f, 0.0f,	   // 19
		0.5f, -0.5f, -0.5f, 0, -1, 0, 1.0f, 0.0f,  // 20
		0.5f, -0.5f, 0.5f, 0, -1, 0, 1.0f, 1.0f,   // 21
		0.5f, 0.5f, -0.5f, 0, 1, 0, 1.0f, 1.0f,	   // 22
		0.5f, 0.5f, 0.5f, 0, 1, 0, 1.0f, 0.0f	   // 23
	};

	std::vector<unsigned int> indices = {
		0, 1, 3,	// x -ve
		3, 2, 0,	// x -ve
		4, 6, 7,	// x +ve
		7, 5, 4,	// x +ve
		9, 13, 15,	// z +ve
		15, 11, 9,	// z +ve
		8, 10, 14,	// z -ve
		14, 12, 8,	// z -ve
		16, 20, 21, // y -ve
		21, 17, 16, // y -ve
		23, 22, 18, // y +ve
		18, 19, 23	// y +ve
	};
	// Test
	/*
	for (float &item : vertices)
	{
		item += 1;
	} /**/
	return Mesh(vertices, indices);
}

Mesh ResourceManager::createPlaneMesh(float width, float length)
{
	std::vector<float> vertices = {
		// x,y,z, nx,ny,nz, s,t
		-width / 2, 0.0f, -length / 2, 0, 1, 0, 0.0f, 0.0f,
		width / 2, 0.0f, -length / 2, 0, 1, 0, 1.0f, 0.0f,
		width / 2, 0.0f, length / 2, 0, 1, 0, 1.0f, 1.0f,
		-width / 2, 0.0f, length / 2, 0, 1, 0, 0.0f, 1.0f};

	std::vector<unsigned int> indices = {
		3, 1, 0,
		3, 2, 1};

	return Mesh(vertices, indices);
}

const Shader *ResourceManager::getShader(const std::string &shaderName)
{

	if (m_shaders.find(shaderName) != m_shaders.end())
	{
		return &m_shaders.at(shaderName);
	}
	// std::cout << "Loading shader: " << shaderName << std::endl;
	std::string vertexShaderName;
	std::string fragmentShaderName;
	for (const fs::directory_entry &entry : fs::directory_iterator(m_shaderPath))
	{
		if (entry.is_regular_file() && entry.path().filename() == shaderName + ".txt")
		{
			std::ifstream file(entry.path());
			if (!file.is_open())
			{
				std::cerr << "Failed to open material file: " << entry.path() << std::endl;
				return nullptr;
			}
			std::string line;
			while (std::getline(file, line))
			{
				std::istringstream iss(line);
				std::string key, value;
				if (std::getline(iss, key, ':') && std::getline(iss, value))
				{
					// std::cout << "Shader key: " << key << ", value: " << value << std::endl;
					key = std::regex_replace(key, std::regex("^ +| +$|( ) +"), "$1");
					value = std::regex_replace(value, std::regex("^ +| +$|( ) +"), "$1");
					value = std::regex_replace(value, std::regex("^\\s+|\\s+$"), "");
					value = std::regex_replace(value, std::regex("\""), "");
					if (key == "vertex")
					{
						vertexShaderName = value;
					}
					else if (key == "fragment")
					{
						fragmentShaderName = value;
					}
				}
			}
			file.close();
			break;
		}
	}
	// std::cout << "Vertex shader name: " << vertexShaderName << std::endl;
	//  std::cout << "Fragment shader name: " << fragmentShaderName << std::endl;

	std::string vertexShaderCode;
	std::string fragmentShaderCode;
	for (const fs::directory_entry &entry : fs::directory_iterator(m_vertexShaderPath))
	{
		// std::cout << "Checking vertex shader file: " << entry.path().filename() << std::endl;
		if (entry.is_regular_file() && entry.path().filename() == vertexShaderName + ".c")
		{
			// std::cout << "Found vertex shader file: " << entry.path() << std::endl;
			std::ifstream vertexShaderFile(entry.path());
			if (!vertexShaderFile.is_open())
			{
				std::cerr << "Failed to open vertex shader file: " << entry.path() << std::endl;
				return nullptr;
			}
			std::getline(vertexShaderFile, vertexShaderCode, '\0');
			vertexShaderFile.close();
			break;
		}
	}
	for (const fs::directory_entry &entry : fs::directory_iterator(m_fragmentShaderPath))
	{
		if (entry.is_regular_file() && entry.path().filename() == fragmentShaderName + ".c")
		{
			// std::cout << "Found fragment shader file: " << entry.path() << std::endl;
			std::ifstream fragmentShaderFile(entry.path());
			if (!fragmentShaderFile.is_open())
			{
				std::cerr << "Failed to open fragment shader file: " << entry.path() << std::endl;
				return nullptr;
			}
			std::getline(fragmentShaderFile, fragmentShaderCode, '\0');
			fragmentShaderFile.close();
			break;
		}
	}
	if (vertexShaderCode.empty())
	{
		std::cerr << "Failed to load shader code for: " << shaderName << "with vertex shader." << vertexShaderName << std::endl;
		return nullptr;
	}
	if (fragmentShaderCode.empty())
	{
		std::cerr << "Failed to load shader code for: " << shaderName << "with fragment shader." << fragmentShaderName << std::endl;
		return nullptr;
	}
	m_shaders.emplace(shaderName, Shader(vertexShaderCode, fragmentShaderCode));
	std::cout << "Shader " << shaderName << " loaded successfully." << std::endl;
	return &m_shaders.at(shaderName);
}

const Texture *ResourceManager::getTexture(const std::string &textureName)
{
	if (m_textures.find(textureName) != m_textures.end())
	{
		return &m_textures.at(textureName);
	}
	if (textureName == "black")
	{
		std::vector<unsigned char> blackData(3, 0); // 1x1 black pixel
		m_textures.emplace(textureName, Texture(blackData.data(), 1, 1, 3, GL_REPEAT));
		return &m_textures.at(textureName);
	}
	else if (textureName == "white")
	{
		std::vector<unsigned char> whiteData(3, 255); // 1x1 white pixel
		m_textures.emplace(textureName, Texture(whiteData.data(), 1, 1, 3, GL_REPEAT));
		return &m_textures.at(textureName);
	}

	// std::cout << "Loading texture: " << textureName << std::endl;
	unsigned char *data = nullptr;
	int width, height, nrChannels;
	for (const fs::directory_entry &entry : fs::directory_iterator(m_texturePath))
	{
		if (entry.is_regular_file() && entry.path().filename().stem() == textureName && (entry.path().extension() == ".png" || entry.path().extension() == ".jpg" || entry.path().extension() == ".jpeg"))
		{
			data = stbi_load(entry.path().string().c_str(), &width, &height, &nrChannels, 0);
			// std::cout << "Loaded texture file: " << entry.path() << " (width: " << width << ", height: " << height << ", channels: " << nrChannels << ")" << std::endl;
			/*for (int i = 0; i < 10; ++i)
			{
				const unsigned char *p = data + i * nrChannels;
				std::cout << "px" << i << ": ";
				for (int c = 0; c < nrChannels; ++c)
					std::cout << int(p[c]) << " ";
				std::cout << "\n";
			}
			std::cout << "\n"; /**/

			if (!data)
			{
				std::cerr << "Failed to load texture: " << entry.path() << std::endl;
				return nullptr;
			}
			// Assuming the texture is 2D and using GL_RGB format for simplicity
			int wrapMode = GL_REPEAT; // Default wrap mode
			if (TEX_WRAP_MODES.find(textureName) != TEX_WRAP_MODES.end())
			{
				wrapMode = TEX_WRAP_MODES.at(textureName);
			}
			m_textures.emplace(textureName, Texture(data, width, height, nrChannels, wrapMode));
			stbi_image_free(data);
			return &m_textures.at(textureName);
		}
	}
	std::cerr << "Texture " << textureName << " not found." << std::endl;
	return nullptr;
}

const Mesh *ResourceManager::getMesh(const std::string &meshName)
{
	if (m_meshes.find(meshName) != m_meshes.end())
	{
		return &m_meshes.at(meshName);
	}
	else if (meshName == "sphere")
	{
		m_meshes.emplace(meshName, createSphereMesh(1.0f, 36, 18));
		return &m_meshes.at(meshName);
	}
	else if (meshName == "cube")
	{
		m_meshes.emplace(meshName, createCubeMesh(1.0f));
		return &m_meshes.at(meshName);
	}
	else if (meshName == "plane")
	{
		m_meshes.emplace(meshName, createPlaneMesh(1.0f, 1.0f));
		return &m_meshes.at(meshName);
	}
	else
	{
		// Should be changed to load from file
		std::cerr << "Mesh " << meshName << " not found." << std::endl;
		return nullptr;
	}
}

const Material *ResourceManager::getMaterial(const std::string &materialName)
{
	if (m_materials.find(materialName) != m_materials.end())
	{
		return &m_materials.at(materialName);
	}
	const Shader *shader = nullptr;
	std::map<std::string, UniformValue> uniformBindings;
	// std::cout << "Loading material: " << materialName << std::endl;

	// Directory handling loop
	for (const fs::directory_entry &entry : fs::directory_iterator(m_materialPath))
	{
		// std::cout << "Checking material file: " << entry.path().filename() << std::endl;
		if (entry.is_regular_file() && entry.path().filename() == materialName + ".txt")
		{
			// std::cout << "Found material file: " << entry.path() << std::endl;
			std::ifstream file(entry.path());
			if (!file.is_open())
			{
				std::cerr << "Failed to open material file: " << entry.path() << std::endl;
				return nullptr;
			}
			// std::cout << "Reading material file: " << entry.path() << std::endl;
			std::string line;
			// Filehandling loop
			std::string key;
			std::string value;
			while (std::getline(file, line))
			{
				// std::cout << "Reading line: " << line << std::endl;

				key = line.substr(0, line.find(':'));
				value = line.substr(line.find(':') + 1);

				// std::cout << "Material key: " << key << ", value: " << value << std::endl;
				if (key == "shader")
				{
					value = std::regex_replace(value, std::regex("^\\s+|\\s+$"), "");
					// std::cout << " value(post whitespace removal): " << value << std::endl;
					value = std::regex_replace(value, std::regex("\""), "");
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
						value = std::regex_replace(value, std::regex("^\\s+|\\s+$"), "");
						// std::cout << " value(post whitespace removal): " << value << std::endl;
						value = std::regex_replace(value, std::regex("\""), "");
						const Texture *texture = getTexture(value);
						if (!texture)
						{
							std::cerr << "Texture " << value << " not found for material: " << materialName << std::endl;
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
							component = std::regex_replace(component, std::regex("[^0-9.]"), "");
							values.push_back(std::stof(component));
						}
						/* std::cout << "Parsed values for uniform " << key << ": ";
						for (const auto &v : values)
						{
							std::cout << v << " ";
						}
						std::cout << std::endl;/* */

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
			m_materials.emplace(materialName, Material(shader, uniformBindings));
			return &m_materials.at(materialName);
		}
	}
	std::cerr << "Material " << materialName << " not found." << std::endl;
	return nullptr;
}