#include "material.h"

Material::Material(const Shader *shader, const std::map<std::string, UniformValue> &uniformBindings = {})
	: m_shader(shader), m_uniformBindings(uniformBindings)
{
}

const Shader *Material::getShader() const
{
	return m_shader;
}

const std::map<std::string, UniformValue> &Material::getUniformBindings() const
{
	return m_uniformBindings;
}

void Material::use() const
{
	m_shader->use();
	for (const auto &pair : m_uniformBindings)
	{
		m_shader->setUniform(pair.first, pair.second);
	}
}