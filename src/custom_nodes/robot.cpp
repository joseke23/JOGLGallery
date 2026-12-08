#include "robot.h"

extern const float ROBOT_SIZE;
extern const float ROBOT_HEAD_SIZE;
// Foot size is always 1
extern const float ROBOT_BODY_SIZE;

extern const float ROBOT_EYE_SIZE;
extern const float ROBOT_ANTENNA_SIZE;

const float MAX_SPEED = 100.0f;
const float ACCEL_CONST = 20.5f;
const float BRAKE_CONST = 50.0f;
Robot::Robot(ResourceManager &resourceManager, std::string name)
	: SGNode(name), m_velocity(0.0f), m_targetPosition(256.0f, 256.0f),
	  m_rollAnimation(0.0f), m_animationTime(0.0f), m_state(RobotState::neutral),
	  m_targetBodyRotation(0.0f), m_currentBodyRotation(0.0f)
{
	std::cout << "Creating Robot Node" << std::endl;
	m_robotPosTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(-10.0f, -4.5f, 10.0f)), "Robot Transform");
	SGTransformNode *robotScaleTransform = new SGTransformNode(glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_SIZE)), "Robot Scale Transform");
	m_robotPosTransform->addChild(robotScaleTransform);
	m_footPosTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.5f, 0.0f)), "Robot Body Transform");
	m_footModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("robotFoot"),
										glm::mat4(1.0f)),
								  "Robot Foot");
	robotScaleTransform->addChild(m_footPosTransform);
	m_footPosTransform->addChild(m_footModel);

	m_bodyRotTransform = new SGTransformNode(glm::mat4(1.0f), "Robot Body Transform"); // Unneeded but might be useful
	m_bodyModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("robotBody"),
										glm::translate(glm::scale(glm::mat4(1.0f), glm::vec3(0.9f, ROBOT_BODY_SIZE, 0.9f)), glm::vec3(0.0f, 1.0f, 0.0f))),
								  "Robot Body");
	m_footPosTransform->addChild(m_bodyRotTransform);
	m_bodyRotTransform->addChild(m_bodyModel);

	m_head = new RobotHead(resourceManager, "Robot Head");
	m_bodyModel->addChild(m_head);

	m_children.push_back(m_robotPosTransform);
	std::cout << "Robot Node Created" << std::endl;
}

void Robot::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{

	SGNode::traverse(parentTransform, models, lights);
}

void Robot::animate(float deltaTime, float currentTime)
{
	// m_bodyRotTransform->transform = glm::rotate(glm::mat4(1.0f), glm::radians(30.0f), glm::vec3(-m_velocity.x, 1.0f, -m_velocity.y));
	// m_velocity = glm::vec2(std::sin(currentTime) * 100, std::cos(currentTime) * 100);

	m_animateBody(deltaTime, currentTime);
	m_animateMovement(deltaTime, currentTime);
	m_head->animate(deltaTime, currentTime);
	m_animationTime += deltaTime;
	// std::cout << "Robot Animation Time: " << m_animationTime << std::endl;
}

// Imagine if PID control was just I control...
void Robot::m_animateMovement(float deltaTime, float currentTime)
{
	deltaTime = glm::min(deltaTime, 0.05f);
	if (m_targetPosition == glm::vec2(256.0f, 256.0f))
	{
		return;
	}
	glm::vec2 error = m_targetPosition - glm::vec2(getPosition().x, getPosition().z);
	float dist = glm::length(error);

	// std::cout << "Robot error: " << glm::length(error) << std::endl;

	glm::vec2 desiredVel(0.0f);
	if (dist < 1e-5f)
	{
		m_targetPosition = glm::vec2(256.0f, 256.0f);
		m_velocity = glm::vec2(0.0f);
		return;
	}

	float speed = glm::min(glm::sqrt(BRAKE_CONST * dist), MAX_SPEED);
	desiredVel = (error / dist) * speed;
	// Move velocity toward desiredVel, limited by ACCEL or BRAKE
	glm::vec2 dv = desiredVel - m_velocity;
	float maxChange = (glm::length(desiredVel) < glm::length(m_velocity) ? BRAKE_CONST : ACCEL_CONST) * deltaTime;
	if (glm::length(dv) > maxChange)
		dv = glm::normalize(dv) * maxChange;
	m_velocity += dv;

	m_animateRoll(deltaTime, m_velocity);
	m_robotPosTransform->translate(glm::vec3(m_velocity.x, 0.0f, m_velocity.y) * deltaTime);
}
void Robot::print()
{
	// TODO
}

glm::vec3 Robot::getPosition() const
{
	return m_robotPosTransform->getPosition();
}
void Robot::m_animateRoll(float deltaTime, glm::vec2 direction)
{
	if (glm::length(m_velocity) < 1e-6f)
	{
		return;
	}
	// std::cout << "Rolling Robot in direction: " << direction.x << ", " << direction.y << std::endl;
	glm::vec3 velocity = glm::vec3(direction.x, 0.0f, direction.y);
	glm::vec3 axis = glm::normalize(glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), velocity));
	float angle = glm::length(velocity) * deltaTime;

	m_footModel->model.modelMatrix = glm::rotate(m_footModel->model.modelMatrix, angle, axis);
}
void Robot::m_animateAngry(float deltaTime, float currentTime)
{
	if (m_animationTime > 1.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	return;
}
void Robot::m_animateAwe(float deltaTime, float currentTime)
{
	if (m_animationTime > 1.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	return;
}
void Robot::m_animateBow(float deltaTime, float currentTime)
{
	if (m_animationTime > 1.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	return;
}
void Robot::m_animateShock(float deltaTime, float currentTime)
{
	if (m_animationTime > 1.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	return;
}
int Robot::goTo(glm::vec2 position)
{

	m_targetPosition = position;
	return 0;
}
int Robot::setState(RobotState state)
{
	if (m_state != RobotState::neutral)
	{
		return 1;
	}
	m_state = state;
	m_animationTime = 0.0f;
	return 0;
}
void Robot::m_animateBody(float deltaTime, float currentTime)
{
	// Fix body rotation to be shortest
	float rotationDifference = std::abs(m_targetBodyRotation - m_currentBodyRotation);
	if (rotationDifference > 0.01f)
	{

		if (rotationDifference < 0.01f)
		{
			m_currentBodyRotation = m_targetBodyRotation;
		}
		else
		{
			m_currentBodyRotation += std::copysign(1.0f, m_targetBodyRotation - m_currentBodyRotation) * deltaTime * 5.0f;
		}
		// std::cout << "Animating body rotation: " << m_currentBodyRotation << std::endl;
		m_bodyRotTransform->transform = glm::rotate(glm::mat4(1.0f), m_currentBodyRotation, glm::vec3(0.0f, 1.0f, 0.0f));
	}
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

bool Robot::isStatic() const
{
	return glm::length(m_velocity) < 0.1f && glm::length(m_targetPosition - glm::vec2(getPosition().x, getPosition().z)) < 0.1f;
}
RobotState Robot::getState() const
{
	return m_state;
}
void Robot::lookAt(glm::vec3 target)
{
	glm::vec3 position = getPosition();
	glm::vec3 direction = glm::normalize(target - position);
	float angle = std::atan2(direction.x, direction.z);
	m_targetBodyRotation = angle;
	std::cout << "Robot body rotation: " << m_targetBodyRotation << std::endl;
	std::cout << "current body rotation: " << m_currentBodyRotation << std::endl;
	m_head->focusEyes(target);
}
void Robot::setPosition(glm::vec3 position)
{
	m_robotPosTransform->transform = glm::translate(glm::mat4(1.0f), position);
}