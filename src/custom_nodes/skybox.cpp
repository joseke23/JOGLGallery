#include "skybox.h"

static glm::mat4 faceTransform(float yaw, float pitch, float roll = 0.0f)
{
	glm::mat4 transform(1.0f);
	transform = glm::rotate(transform, glm::radians(yaw), glm::vec3(0.0f, 1.0f, 0.0f));
	transform = glm::rotate(transform, glm::radians(pitch), glm::vec3(1.0f, 0.0f, 0.0f));
	transform = glm::rotate(transform, glm::radians(roll), glm::vec3(0.0f, 0.0f, 1.0f));
	transform = glm::translate(transform, glm::vec3(0.0f, 0.5f, 0.0f));
	return transform;
}

const glm::mat4 Skybox::SKYBOX_TRANSFORMS[6] = {
	faceTransform(0.0f, -90.0f),   // Front
	faceTransform(-90.0f, -90.0f), // Right
	faceTransform(180.0f, -90.0f), // Back
	faceTransform(90.0f, -90.0f),  // Left
	faceTransform(180.0f, 0.0f),   // Top
	faceTransform(180.0f, 180.0f)  // Bottom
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
Skybox::Skybox(const Mesh *planeMesh, const Shader *shader, const Texture *texture, std::string name, float distance)
	: SGNode(name), m_planeMesh(planeMesh), m_distance(distance)
{
	for (int i = 0; i < 6; i++)
	{
		m_materials[i] = new Material(shader, {{"skyboxTex", texture}, {"face", i}});
	}
}

void Skybox::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{

	for (int i = 0; i < 6; i++)
	{
		if (m_materials[i] != nullptr)
		{
			Model model(m_planeMesh, m_materials[i], parentTransform * glm::translate(glm::mat4(1.0f), position) * glm::scale(glm::mat4(1.0f), glm::vec3(m_distance)) * SKYBOX_TRANSFORMS[i]);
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
