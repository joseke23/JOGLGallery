#include "skybox.h"

const glm::mat4 Skybox::SKYBOX_TRANSFORMS[6] = {
	glm::scale(glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)), glm::vec3(10.0f, 10.0f, 10.0f)),  // Right
	glm::scale(glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)), glm::vec3(10.0f, 10.0f, 10.0f)), // Left
	glm::scale(glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)), glm::vec3(10.0f, 10.0f, 10.0f)), // Top
	glm::scale(glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)), glm::vec3(10.0f, 10.0f, 10.0f)),  // Bottom
	glm::scale(glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)), glm::vec3(10.0f, 10.0f, 10.0f)), // Back
	glm::scale(glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(0.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)), glm::vec3(10.0f, 10.0f, 10.0f))	   // Front
};

Skybox::Skybox(const Mesh *planeMesh, const Material *materials[6], std::string name)
	: SGNode(name), m_planeMesh(planeMesh)
{
	for (int i = 0; i < 6; i++)
	{
		m_materials[i] = materials[i];
		std::cout << "Material " << i << " set." << materials[i] << std::endl;
	}
}

void Skybox::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{

	for (int i = 0; i < 6; i++)
	{
		if (m_materials[i] != nullptr)
		{
			Model model(m_planeMesh, m_materials[i], parentTransform * SKYBOX_TRANSFORMS[i]);
			models.push_back(model);
		}
	}
	SGNode::traverse(parentTransform, models, lights);
}

void Skybox::print()
{
	// TODO
}

void Skybox::setMaterial(int index, Material *material)
{
	// TODO
}
