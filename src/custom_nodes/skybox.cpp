#include "skybox.h"

const glm::mat4 Skybox::SKYBOX_TRANSFORMS[6] = {
	glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)),  // Right
	glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)), // Left
	glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)), // Top
	glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)),  // Bottom
	glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f)), // Back
	glm::translate(glm::rotate(glm::mat4(1.0f), glm::radians(0.0f), glm::vec3(0.0f, 1.0f, 0.0f)), glm::vec3(0.0f, 10.0f, 0.0f))	   // Front
};

Skybox::Skybox(const Mesh *planeMesh, const Material *materials[6], std::string name, float distance)
	: SGNode(name), m_planeMesh(planeMesh), m_distance(distance)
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
			Model model(m_planeMesh, m_materials[i], parentTransform * glm::scale(SKYBOX_TRANSFORMS[i], glm::vec3(m_distance)));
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
