#include <light.h>

Light::Light(glm::vec3 position, glm::vec3 color, LightType type, glm::vec3 direction, glm::vec3 attenuation, float innerConeAngle, float outerConeAngle)
    : position(position), color(color), type(type), direction(direction), attenuation(attenuation), innerConeAngle(innerConeAngle), outerConeAngle(outerConeAngle)
{
}