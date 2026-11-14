#ifndef LIGHT
#define LIGHT
#include <glm/glm.hpp>
enum class LightType
{
    DIRECTIONAL,
    POINT,
    SPOT
};
class Light
{
public:
    glm::vec3 position;
    glm::vec3 color;
    glm::vec3 direction;
    float intensity;
    float range;
    float innerConeAngle;
    float outerConeAngle;
    LightType type;

    Light(glm::vec3 position = glm::vec3(0.0f), glm::vec3 color = glm::vec3(1.0f), LightType type = LightType::POINT, glm::vec3 direction = glm::vec3(0.0f, -1.0f, 0.0f), float intensity = 1.0f, float range = 10.0f, float innerConeAngle = 0.5f, float outerConeAngle = 0.6f);
};
#endif