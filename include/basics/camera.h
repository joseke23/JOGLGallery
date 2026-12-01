#ifndef CAMERA
#define CAMERA
#include <glm/glm.hpp>
#include <input_handler.h>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
private:
    glm::vec3 m_direction;
    glm::vec3 m_up;
    glm::vec3 m_right;
    glm::mat4 m_viewMatrix;

    glm::mat4 m_projectionMatrix;

    // Clamped to 90 degrees
    float m_yaw;
    float m_pitch;

    float m_fov;
    float m_width;
    float m_height;
    bool m_ortho;
    float m_nearPlane;
    float m_farPlane;

    void calcProjectionMatrix();

public:
    glm::vec3 position;
    float speed = 0.2f;
    float sensitivity = 0.0015f; // Pixels to radians

    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3 target = glm::vec3(0.0f, 0.0f, -1.0f),
           glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float fov = glm::radians(45.0f), float width = 640,
           float height = 480, bool ortho = false, float nearPlane = 0.1, float farPlane = 500.0f);
    void setProjection(float fov, float aspectRatio, float nearPlane, float farPlane);
    void setFov(float fov);

    void setViewAngle(glm::vec3 direction, glm::vec3 up, glm::vec3 right);
    void changeViewAngle(glm::vec3 rotation);
    void update(Change change);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;
    float getFov() const;

    void ProcessMouseMovement(float xoffset, float yoffset);
};
#endif