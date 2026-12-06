#include "robot.h"

Robot::Robot(ResourceManager &resourceManager, std::string name)
	: SGNode(name)
{
	std::cout << "Creating Robot Node" << std::endl;
	m_robotTransform = new SGTransformNode(glm::mat4(1.0f), "Robot Transform");
	SGModelNode *bodyModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("standard"),
												   glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f)), glm::vec3(1.0f, 2.0f, 1.0f))),
											 "Robot Body");
	m_robotTransform->addChild(bodyModel);

	m_foot = new SGTransformNode(glm::mat4(1.0f), "Robot Foot Transform");
	SGModelNode *footModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("standard"),
												   glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -1.0f, 0.0f)), glm::vec3(1.0f, 0.5f, 1.0f))),
											 "Robot Foot");
	bodyModel->addChild(m_foot);
	m_foot->addChild(footModel);

	/*m_head = new RobotHead(resourceManager, "Robot Head");
	bodyModel->addChild(m_head);
*/
	m_children.push_back(m_robotTransform);
	std::cout << "Robot Node Created" << std::endl;
}

void Robot::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{

	SGNode::traverse(parentTransform, models, lights);
}

void Robot::animate(float deltaTime)
{
	// TODO
}

void Robot::print()
{
	// TODO
}

glm::vec3 Robot::getPosition() const
{
	return m_robotTransform->getPosition();
}