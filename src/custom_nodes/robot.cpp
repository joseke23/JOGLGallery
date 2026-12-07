#include "robot.h"

extern const float ROBOT_SIZE;
extern const float ROBOT_HEAD_SIZE;
// Foot size is always 1
extern const float ROBOT_BODY_SIZE;

extern const float ROBOT_EYE_SIZE;
extern const float ROBOT_ANTENNA_SIZE;
Robot::Robot(ResourceManager &resourceManager, std::string name)
	: SGNode(name), m_rollDirection(0.0f)
{
	std::cout << "Creating Robot Node" << std::endl;
	m_robotTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -4.5f, 0.0f)), "Robot Transform");
	SGTransformNode *robotScaleTransform = new SGTransformNode(glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_SIZE)), "Robot Scale Transform");
	m_robotTransform->addChild(robotScaleTransform);
	m_footTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.5f, 0.0f)), "Robot Body Transform");
	m_footModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("robotFoot"),
										glm::mat4(1.0f)),
								  "Robot Foot");
	robotScaleTransform->addChild(m_footTransform);
	m_footTransform->addChild(m_footModel);

	m_bodyTransform = new SGTransformNode(glm::mat4(1.0f), "Robot Body Transform"); // Unneeded but might be useful
	m_bodyModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("robotBody"),
										glm::translate(glm::scale(glm::mat4(1.0f), glm::vec3(0.9f, ROBOT_BODY_SIZE, 0.9f)), glm::vec3(0.0f, 1.0f, 0.0f))),
								  "Robot Body");
	m_footTransform->addChild(m_bodyTransform);
	m_bodyTransform->addChild(m_bodyModel);

	m_head = new RobotHead(resourceManager, "Robot Head");
	m_bodyModel->addChild(m_head);

	m_children.push_back(m_robotTransform);
	std::cout << "Robot Node Created" << std::endl;
}

void Robot::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{

	SGNode::traverse(parentTransform, models, lights);
}

void Robot::animate(float deltaTime, float currentTime)
{
	// m_bodyTransform->transform = glm::rotate(glm::mat4(1.0f), glm::radians(30.0f), glm::vec3(-m_rollDirection.x, 1.0f, -m_rollDirection.y));
	m_rollDirection = glm::vec2(std::sin(currentTime) * 100, std::cos(currentTime) * 100);

	m_animateBody(deltaTime, currentTime);
	m_animateMovement(deltaTime, currentTime);
	m_head->animate(deltaTime, currentTime);
}

// Imagine if PID control was just I control...
void Robot::m_animateMovement(float deltaTime, float currentTime)
{
	if (glm::length(m_rollDirection) < 1e-6f && glm::length(m_targetPosition - glm::vec2(getPosition().x, getPosition().z)) < 1e-6f)
	{
		return;
	}
	if (glm::length(m_rollDirection) < 1.0f)
	{

		m_rollDirection += glm::normalize(m_targetPosition - glm::vec2(getPosition().x, getPosition().z)) / 10.0f;
	}
	m_animateRoll(deltaTime, m_rollDirection);
}
void Robot::print()
{
	// TODO
}

glm::vec3 Robot::getPosition() const
{
	return m_robotTransform->getPosition();
}
void Robot::m_animateRoll(float deltaTime, glm::vec2 direction)
{
	if (glm::length(m_rollDirection) < 1e-6f)
	{
		return;
	}
	// std::cout << "Rolling Robot in direction: " << direction.x << ", " << direction.y << std::endl;
	glm::vec3 velocity = glm::vec3(direction.x, 0.0f, direction.y) * deltaTime;
	glm::vec3 axis = glm::normalize(glm::cross(velocity, glm::vec3(0.0f, 1.0f, 0.0f)));
	float angle = glm::length(velocity) * deltaTime;
	m_footModel->model.modelMatrix = glm::rotate(m_footModel->model.modelMatrix, angle, axis);
}
void Robot::m_animateAngry(float deltaTime, float currentTime)
{
	if (m_animationTime > 5.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	return;
}
void Robot::m_animateAwe(float deltaTime, float currentTime)
{
	if (m_animationTime > 5.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	return;
}
void Robot::m_animateBow(float deltaTime, float currentTime)
{
	if (m_animationTime > 5.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	return;
}
void Robot::m_animateShock(float deltaTime, float currentTime)
{
	if (m_animationTime > 5.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	return;
}
void Robot::goTo(glm::vec2 position, float deltaTime)
{
	if (glm::length(position - glm::vec2(getPosition().x, getPosition().z)) < 1e-6f || m_targetPosition == glm::vec2(0.0f, 0.0f))
	{
		return;
	}
	m_targetPosition = position;
}
void Robot::setState(RobotState state)
{
	if (m_animationTime > 0.0f)
	{
		return;
	}
	m_state = state;
}
void Robot::m_animateBody(float deltaTime, float currentTime)
{
	switch (m_state)
	{
	case RobotState::angry:
		m_animateAngry(deltaTime, currentTime);
		break;
	case RobotState::awe:
		m_animateAwe(deltaTime, currentTime);
		break;
	case RobotState::bow:
		m_animateBow(deltaTime, currentTime);
		break;
	case RobotState::shock:
		m_animateShock(deltaTime, currentTime);
		break;
	default:
		break;
	}
}
