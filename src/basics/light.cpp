#include <light.h>

Light::Light(glm::vec3 position, glm::vec3 color, LightType type, glm::vec3 direction, float intensity, float range, float innerConeAngle, float outerConeAngle)
    : position(position), color(color), type(type), direction(direction), intensity(intensity), range(range), innerConeAngle(innerConeAngle), outerConeAngle(outerConeAngle)
{
}