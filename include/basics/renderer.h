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
    void setUniform(unsigned int shader, const std::string &name, UniformValue value) const;
    void useMaterial(const Material &material) const;
    void loadShader(const Shader &shader) const;
    void drawMesh(const Mesh &mesh) const;

public:
    Renderer();

    void renderModel(const Model &model, const std::vector<Light> &lights, const Camera &camera);
    void renderModels(const std::vector<Model> &models, const std::vector<Light> &lights, const Camera &camera);
};
#endif