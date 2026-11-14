#ifndef CAMERA
#define CAMERA
#include <glm/glm.hpp>
class Camera
{
private:
    glm::vec3 direction;
    glm::vec3 up;
    glm::vec3 right;

public:
    glm::vec3 position;
    glm::mat4 perspectiveMatrix;

    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3 target = glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f));
    void setPerspective(float fov, float aspectRatio, float nearPlane, float farPlane);
    void setViewAngle(glm::vec3 direction, glm::vec3 up, glm::vec3 right);
    void changeViewAngle(glm::vec3 rotation);

    glm::vec3 getDirection() const;
    glm::vec3 getUp() const;
    glm::vec3 getRight() const;
};
#endif