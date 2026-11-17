#include "renderer.h"

void Renderer::setUniform(unsigned int shader, const std::string &name, UniformValue value) const
{
	// TODO
}

void Renderer::useMaterial(const Material &material) const
{
	// TODO
}

void Renderer::loadShader(const Shader &shader) const
{
	// TODO
}

void Renderer::drawMesh(const Mesh &mesh) const
{
	// TODO
}

Renderer::Renderer()
{
	// TODO
}

void Renderer::renderModel(const Model &model, const std::vector<Light> &lights, const Camera &camera)
{
	int textureUnit = 0;
	model.material->use(textureUnit);
	model.mesh->draw(GL_TRIANGLES);
	// std::cout << "Rendering model " << std::endl;
}

void Renderer::renderModels(const std::vector<Model> &models, const std::vector<Light> &lights, const Camera &camera)
{
	// TODO
}
