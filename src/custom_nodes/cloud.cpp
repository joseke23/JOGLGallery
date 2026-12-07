#include "cloud.h"

Cloud::Cloud(ResourceManager &resourceManager, std::string name)
	: SGNode(name)
{
	std::random_device rd;
	std::mt19937 gen(std::hash<std::string>{}(name) + rd());

	std::uniform_real_distribution<float> dist(0.0f, 1.0f);
	m_speed = dist(gen) * 5.0f + 1.0f;

	Material *cloudMaterial = new Material(*resourceManager.getMaterial("dog"));
	cloudMaterial->setUniform("diffuseTex", resourceManager.getTexture("cloud" + std::to_string(static_cast<int>(dist(gen) * 3 + 1))));
	cloudMaterial->setUniform("emmissiveTex", resourceManager.getTexture("black"));
	SGModelNode *cloudModel = new SGModelNode(Model(resourceManager.getMesh("plane"), cloudMaterial,
													glm::translate(glm::scale(glm::mat4(1.0f), glm::vec3(dist(gen) * 10 + 1)), glm::vec3(dist(gen) * 10.0f - 5.0f, 0.0f, dist(gen) * 3)), true),
											  "Cloud Model");
	m_cloudTransform = new SGTransformNode(glm::mat4(1.0f), "Cloud Transform");
	m_cloudTransform->addChild(cloudModel);
	m_children.push_back(m_cloudTransform);
}

void Cloud::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	SGNode::traverse(parentTransform, models, lights);
}

void Cloud::print()
{
	// TODO
}

void Cloud::animate(float deltaTime, float currentTime)
{
	m_cloudTransform->transform = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 20.0f, std::fmod(currentTime * m_speed, 200.0f) - 100.0f));
}
