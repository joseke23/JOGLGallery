#include "robot_head.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/euler_angles.hpp>
const float ROBOT_SIZE = 1.0f;
const float ROBOT_HEAD_SIZE = 1.0f;
// Foot size is always 1
const float ROBOT_BODY_SIZE = 0.6f;

const float ROBOT_EYE_SIZE = 0.05f;
const float ROBOT_ANTENNA_SIZE = 0.1f;
RobotHead::RobotHead(ResourceManager &resourceManager, std::string name)
	: SGTransformNode(glm::translate(glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_HEAD_SIZE)), glm::vec3(0.0f, 1.5f, 0.0f)), name),
	  m_eyeMaterial(new Material(*resourceManager.getMaterial("robotEye")))
{
	m_headMaterial = new Material(*resourceManager.getMaterial("robotHead"));

	// ------HEAD------
	m_headModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_headMaterial,
										glm::scale(glm::mat4(1.0f), glm::vec3(0.5f))),
								  "Robot Head Model");
	m_children.push_back(m_headModel);
	// ------EYES------
	SGTransformNode *eyeL1Transform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(-0.13f, 0.42f, 0.25f)), "Robot Left Eye 1 Transform");
	m_eyeL1 = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_eyeMaterial,
									glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_EYE_SIZE))),
							  "Robot Left Eye 1");
	eyeL1Transform->addChild(m_eyeL1);
	m_children.push_back(eyeL1Transform);

	SGTransformNode *eyeL2Transform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(-0.14f, 0.3f, 0.37f)), "Robot Left Eye 2 Transform");
	m_eyeL2 = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_eyeMaterial,
									glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_EYE_SIZE))),
							  "Robot Left Eye 2");
	eyeL2Transform->addChild(m_eyeL2);
	m_children.push_back(eyeL2Transform);

	SGTransformNode *eyeL3Transform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(-0.28f, 0.3f, 0.28f)), "Robot Left Eye 3 Transform");
	m_eyeL3 = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_eyeMaterial,
									glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_EYE_SIZE))),
							  "Robot Left Eye 3");
	eyeL3Transform->addChild(m_eyeL3);
	m_children.push_back(eyeL3Transform);

	SGTransformNode *eyeR1Transform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.13f, 0.42f, 0.25f)), "Robot Right Eye 1 Transform");
	m_eyeR1 = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_eyeMaterial,
									glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_EYE_SIZE))),
							  "Robot Right Eye 1");
	eyeR1Transform->addChild(m_eyeR1);
	m_children.push_back(eyeR1Transform);

	SGTransformNode *eyeR2Transform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.14f, 0.3f, 0.37f)), "Robot Right Eye 2 Transform");
	m_eyeR2 = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_eyeMaterial,
									glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_EYE_SIZE))),
							  "Robot Right Eye 2");
	eyeR2Transform->addChild(m_eyeR2);
	m_children.push_back(eyeR2Transform);
	SGTransformNode *eyeR3Transform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.28f, 0.3f, 0.28f)), "Robot Right Eye 3 Transform");
	m_eyeR3 = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_eyeMaterial,
									glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_EYE_SIZE))),
							  "Robot Right Eye 3");
	eyeR3Transform->addChild(m_eyeR3);
	m_children.push_back(eyeR3Transform);

	SGTransformNode *eyeCTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.15f, 0.45f)), "Robot Center Eye Transform");
	m_eyeC = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_eyeMaterial,
								   glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_EYE_SIZE * 2))),
							 "Robot Center Eye");
	eyeCTransform->addChild(m_eyeC);
	m_children.push_back(eyeCTransform);
	// ------ANTENNA------
	m_antennaTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.2f, 0.5f, 0.0f)), "Robot Antenna Transform");
	m_antenna = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("robotAntenna"),
									  glm::scale(glm::mat4(1.0f), glm::vec3(0.03f, 0.4f, 0.03f))),
								"Robot Antenna");
	m_antennaTransform->addChild(m_antenna);
	m_children.push_back(m_antennaTransform);

	// ------MANDIBLES------
	SGTransformNode *mandibleLTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(-0.2f, 0.0f, 0.5f)), "Robot Left Mandible Transform");
	m_mandibleLRotationTransform = new SGTransformNode(glm::mat4(1.0f), "Robot Left Mandible Rotation Transform");
	mandibleLTransform->addChild(m_mandibleLRotationTransform);
	m_mandibleL = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("robotMandible"),
										glm::scale(glm::mat4(1.0f), glm::vec3(0.07f, 0.2f, 0.07f)) * glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 1.0f, 0.0f))),
								  "Robot Left Mandible");

	m_mandibleLRotationTransform->addChild(m_mandibleL);
	m_children.push_back(mandibleLTransform);

	SGTransformNode *mandibleRTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.2f, 0.0f, 0.5f)), "Robot Right Mandible Transform");
	m_mandibleRRotationTransform = new SGTransformNode(glm::mat4(1.0f), "Robot Right Mandible Rotation Transform");
	mandibleRTransform->addChild(m_mandibleRRotationTransform);
	m_mandibleR = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("robotMandible"),
										glm::scale(glm::mat4(1.0f), glm::vec3(0.07f, 0.2f, 0.07f)) * glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 1.0f, 0.0f))),
								  "Robot Right Mandible");
	m_mandibleRRotationTransform->addChild(m_mandibleR);
	m_children.push_back(mandibleRTransform);

	/**/
}

void RobotHead::animate(float deltaTime, float currentTime)
{
	focusEyes(glm::vec3(0.0f, 0.0f, -currentTime * 10.0f));
	setEyeDilation((std::sin(currentTime * 5.0f) + 1.0f) / 2.0f);
	float rotation = (std::sin(currentTime * 2.0f) + 1.0f) / 2.0f * glm::radians(30.0f);
	m_setMandibleRotation(glm::vec3(rotation, 0.0f, rotation));
	m_headMaterial->setUniform("percentage", (std::sin(currentTime * 2.0f) + 1.0f) / 2.0f);
	m_headMaterial->setUniform("headColor", glm::vec3(1.0f, 0.0f, 0.0f));
}
// Uses euler angles
void RobotHead::m_setMandibleRotation(glm::vec3 rotation)
{
	m_mandibleLRotationTransform->transform = glm::eulerAngleZ(rotation.z) * glm::eulerAngleY(rotation.y) * glm::eulerAngleX(rotation.x);
	m_mandibleRRotationTransform->transform = glm::eulerAngleZ(-rotation.z) * glm::eulerAngleY(-rotation.y) * glm::eulerAngleX(rotation.x);
}
void RobotHead::print()
{
	// TODO
}

void RobotHead::setEyeColor(glm::vec3 color)
{
	m_eyeMaterial->setUniform("eyeColor", color);
}

void RobotHead::setEyeDilation(float dilation)
{
	m_eyeMaterial->setUniform("dilation", dilation);
}

void RobotHead::focusEyes(glm::vec3 target)
{
	// std::cout << "Focusing eyes on target: " << target.x << ", " << target.y << ", " << target.z << std::endl;
	m_eyeMaterial->setUniform("lookAt", target);
}

void RobotHead::setHeadColor(glm::vec3 color)
{
	// TODO
}

void RobotHead::setHeadPercentage(float percentage)
{
	// TODO
}
