#ifndef RENDERER
#define RENDERER

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "model.h"
#include "light.h"
#include "camera.h"
#include <vector>
class Renderer
{
private:
    void setupLights(const std::vector<Light> &lights, const Shader *shader, int &textureUnit);
    void setupCamera(const Camera &camera, const Shader *shader, int &textureUnit, glm::mat4 modelMatrix = glm::mat4(1.0f));

public:
    Renderer();

    void renderModel(const Model &model, const std::vector<Light> &lights, const Camera &camera);
    void renderModels(const std::vector<Model> &models, const std::vector<Light> &lights, const Camera &camera);
};
#endif