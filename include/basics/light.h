#ifndef LIGHT
#define LIGHT
#include <glm/glm.hpp>
enum class LightType
{
    DIRECTIONAL = 0,
    POINT = 1,
    SPOT = 2
};
class Light
{
public:
    glm::vec3 position;
    glm::vec3 color;
    LightType type;
    glm::vec3 direction;
    float innerConeAngle;
    float outerConeAngle;
    glm::vec3 attenuation; // Constant, Linear, Quadratic

    Light(glm::vec3 position = glm::vec3(0.0f), glm::vec3 color = glm::vec3(1.0f), LightType type = LightType::POINT, glm::vec3 attenuation = glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3 direction = glm::vec3(-1.0f, 0.0f, 0.0f), float innerConeAngle = 0.5f, float outerConeAngle = 0.6f);
};
#endif
// Could have each light type handled separately in order to save on branching in shader.
// Would lead to additional complexity and for this reason no