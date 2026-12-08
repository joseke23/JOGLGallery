#include "camera.h"

#include <iostream>

Camera::Camera(glm::vec3 position, glm::vec3 target, glm::vec3 up, float fov, float width, float height, bool ortho, float nearPlane, float farPlane)
	: position(position), m_fov(fov), m_width(width), m_height(height), m_ortho(ortho), m_nearPlane(nearPlane), m_farPlane(farPlane)
{
	m_direction = glm::normalize(target - position);
	m_right = glm::normalize(glm::cross(m_direction, up));
	m_up = glm::normalize(glm::cross(m_right, m_direction));
	m_viewMatrix = glm::lookAt(position, position + m_direction, m_up);

	m_yaw = glm::degrees(atan2(m_direction.z, m_direction.x));
	m_pitch = glm::degrees(asin(m_direction.y));
	calcProjectionMatrix();
}

void Camera::setProjection(float fov, float aspectRatio, float nearPlane, float farPlane)
{
	m_fov = fov;
	m_width = aspectRatio;
	m_height = 1.0f;
	m_nearPlane = nearPlane;
	m_farPlane = farPlane;
	calcProjectionMatrix();
}
void Camera::setFov(float fov)
{
	m_fov = fov;
	calcProjectionMatrix();
}
void Camera::setViewAngle(glm::vec3 direction, glm::vec3 up, glm::vec3 right)
{
}

void Camera::changeViewAngle(glm::vec3 rotation)
{
	glm::mat4 rotationMatrix = glm::rotate(glm::mat4(1.0f), rotation.y, glm::vec3(0, 1, 0)) *
							   glm::rotate(glm::mat4(1.0f), rotation.x, glm::vec3(1, 0, 0)) *
							   glm::rotate(glm::mat4(1.0f), rotation.z, glm::vec3(0, 0, 1));
	m_direction = glm::normalize(glm::vec3(rotationMatrix * glm::vec4(m_direction, 0.0f)));
	m_right = glm::normalize(glm::cross(m_direction, m_up));
	m_up = glm::normalize(glm::cross(m_right, m_direction));
}

void Camera::calcProjectionMatrix()
{
	if (m_ortho)
	{
		const float halfHeight = 1.0f;
		const float halfWidth = halfHeight * (float)m_width / (float)m_height;
		m_projectionMatrix = glm::ortho(
			-halfWidth, halfWidth, -halfHeight, halfHeight,
			m_nearPlane, m_farPlane);
	}
	else
	{
		m_projectionMatrix = glm::perspective(
			m_fov, (float)m_width / (float)m_height, m_nearPlane, m_farPlane);
	}
}
glm::mat4 Camera::getViewMatrix() const
{
	// std::cout << "Camera position: " << position.x << ", " << position.y << ", " << position.z << std::endl;
	return m_viewMatrix;
}
glm::mat4 Camera::getProjectionMatrix() const
{
	// std::cout << "Camera projection matrix: " << std::endl;
	return m_projectionMatrix;
}

float Camera::getFov() const
{
	return m_fov;
}
void Camera::update(Change change)
{

	changeViewAngle(change.rotationChange);

	position += (change.positionChange.x * m_right + glm::vec3(0.0f, change.positionChange.y / 2, 0.0f) - change.positionChange.z * m_direction) * speed;
	m_viewMatrix = glm::lookAt(position, position + m_direction, m_up);
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset)
{
	// CHECK drifts
	xoffset *= sensitivity;
	yoffset *= sensitivity;

	m_yaw += xoffset;
	m_pitch += yoffset;
	m_pitch = glm::clamp(m_pitch, glm::radians(-89.0f), glm::radians(89.0f));

	m_direction = glm::normalize(glm::vec3(glm::cos(m_pitch) * glm::cos(m_yaw),
										   glm::sin(m_pitch),
										   glm::cos(m_pitch) * glm::sin(m_yaw)));
	m_right = glm::normalize(glm::cross(m_direction, glm::vec3(0.0f, 1.0f, 0.0f)));
	m_up = glm::normalize(glm::cross(m_right, m_direction));

	m_viewMatrix = glm::lookAt(position, position + m_direction, m_up);
}