#ifndef RENDERER
#define RENDERER

#include "model.h"
#include "light.h"
#include "camera.h"
#include <vector>
class Renderer
{
private:
    void setUniform(unsigned int shader, const std::string &name, UniformValue value) const;
    void useMaterial(const Material &material) const;

public:
    Renderer();

    void renderModel(const Model &model, const std::vector<Light> &lights, const Camera &camera);
    void renderModels(const std::vector<Model> &models, const std::vector<Light> &lights, const Camera &camera);
};
#endif