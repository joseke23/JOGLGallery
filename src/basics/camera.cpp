#include "camera.h"

Camera::Camera(glm::vec3 position, glm::vec3 target, glm::vec3 up, float fov, float width, float height, bool ortho, float nearPlane, float farPlane)
	: position(position), m_fov(fov), m_width(width), m_height(height), m_ortho(ortho), m_nearPlane(nearPlane), m_farPlane(farPlane)
{
	m_direction = glm::normalize(target - position);
	m_right = glm::normalize(glm::cross(m_direction, up));
	m_up = glm::normalize(glm::cross(m_right, m_direction));
	calcProjectionMatrix();
	m_viewMatrix = glm::mat4(1.0f);		  // glm::lookAt(position, position + m_direction, m_up);
	m_projectionMatrix = glm::mat4(1.0f); // glm::perspective(m_fov, m_width / m_height, m_nearPlane, m_farPlane);
}

void Camera::setProjection(float fov, float aspectRatio, float nearPlane, float farPlane)
{
	// TODO
}

void Camera::setViewAngle(glm::vec3 direction, glm::vec3 up, glm::vec3 right)
{
}

void Camera::changeViewAngle(glm::vec3 rotation)
{
	// TODO
}

void Camera::calcProjectionMatrix()
{
	// TODO
}
glm::mat4 Camera::getViewMatrix() const
{
	return m_viewMatrix;
}
glm::mat4 Camera::getProjectionMatrix() const
{
	return m_projectionMatrix;
}