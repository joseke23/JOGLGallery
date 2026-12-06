#include "gallery.h"

Gallery::Gallery(ResourceManager &resourceManager, std::string name)
	: SGNode(name)
{
	// Section 1
	m_floor1 = new SGModelNode(Model(resourceManager.getMesh("plane"), resourceManager.getMaterial("wood"),
									 glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(-10.0f, -5.0f, 0.0f)), glm::vec3(10.0f, 1.0f, 30.0f))),
							   "Floor 1");
	m_leftWall = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("standard"),
									   glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(-15.0f, 0.0f, 0.0f)), glm::vec3(1.0f, 10.0f, 30.0f))),
								 "Left Wall");
	m_backWall1 = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("standard"),
										glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(-10.0f, 0.0f, -15.0f)), glm::vec3(10.0f, 10.0f, 1.0f))),
								  "Back Wall 1");
	// Section 2
	m_floor2 = new SGModelNode(Model(resourceManager.getMesh("plane"), resourceManager.getMaterial("standard"),
									 glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -5.0f, 0.0f)), glm::vec3(10.0f, 1.0f, 30.0f))),
							   "Floor 2");
	// Section 3
	m_floor3 = new SGModelNode(Model(resourceManager.getMesh("plane"), resourceManager.getMaterial("standard"),
									 glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, -5.0f, 0.0f)), glm::vec3(10.0f, 1.0f, 30.0f))),
							   "Floor 3");
	m_rightWall = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("standard"),
										glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(15.0f, 0.0f, 0.0f)), glm::vec3(1.0f, 10.0f, 30.0f))),
								  "Right Wall");
	m_backWall3 = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("standard"),
										glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, 0.0f, -15.0f)), glm::vec3(10.0f, 10.0f, 1.0f))),
								  "Back Wall 3");

	m_children.push_back(m_floor1);
	m_children.push_back(m_leftWall);
	m_children.push_back(m_backWall1);

	m_children.push_back(m_floor2);

	m_children.push_back(m_floor3);
	m_children.push_back(m_rightWall);
	m_children.push_back(m_backWall3);

	SGTransformNode *phoneTrans = new SGTransformNode(glm::mat4(1.0f), "Phone Transform");
	m_children.push_back(phoneTrans);
	// Phone Setup
	phoneTrans->addChild(new Phone(resourceManager, "Phone"));
	phoneTrans->rotate(glm::vec3(0.0f, 45.0f, 0.0f));
	phoneTrans->translate(glm::vec3(-10.0f, -5.0f, -5.0f));
	phoneTrans->scale(glm::vec3(2.0f));

	// Robot Setup
	m_robot = new Robot(resourceManager, "Robot");
	m_children.push_back(m_robot);
}

void Gallery::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{

	SGNode::traverse(parentTransform, models, lights);
}

void Gallery::print()
{
	SGNode::print();
}
