#include "renderer.h"

void Renderer::setupLights(const std::vector<Light> &lights, const Shader *shader, int &textureUnit)
{
	shader->setUniform("numLights", (int)lights.size(), textureUnit);
	// std::cout << "Number of lights: " << std::to_string(lights.size()) << std::endl;
	std::string lightName;
	for (int i = 0; i < lights.size(); i++)
	{
		lightName = "lights[" + std::to_string(i) + "]";

		shader->setUniform(lightName + ".position", lights[i].position, textureUnit);
		shader->setUniform(lightName + ".color", lights[i].color, textureUnit);
		shader->setUniform(lightName + ".type", (int)lights[i].type, textureUnit);
		shader->setUniform(lightName + ".direction", lights[i].direction, textureUnit);
		shader->setUniform(lightName + ".attenuation", lights[i].attenuation, textureUnit);
		// Yet to be tested
		shader->setUniform(lightName + ".innerConeLimit", lights[i].innerConeAngle, textureUnit);
		shader->setUniform(lightName + ".outerConeLimit", lights[i].outerConeAngle, textureUnit);
	}
	shader->setUniform("highestIntensity", 1.0f, textureUnit);
}
void Renderer::setupCamera(const Camera &camera, const Shader *shader, int &textureUnit, glm::mat4 modelMatrix)
{

	glm::mat4 mvpMatrix = camera.getProjectionMatrix() * camera.getViewMatrix() * modelMatrix;
	// std::cout << "MVP Matrix is 1?: " << std::to_string(mvpMatrix == glm::mat4(1.0f)) << std::endl;
	shader->setUniform("mvpMatrix", mvpMatrix, textureUnit);
	shader->setUniform("modelMatrix", modelMatrix, textureUnit);
	shader->setUniform("viewPos", camera.position, textureUnit);
}

Renderer::Renderer()
{
}

void Renderer::renderModel(const Model &model, const std::vector<Light> &lights, const Camera &camera)
{
	int textureUnit = 0;
	// ASSUMES THAT THE MODEL MATRIX IS THE WORLDSPACE COORDS

	model.material->use(textureUnit);
	setupLights(lights, model.material->getShader(), textureUnit);
	setupCamera(camera, model.material->getShader(), textureUnit, model.modelMatrix);
	model.mesh->draw(GL_TRIANGLES);
	// std::cout << "Rendering model " << std::endl;
}

void Renderer::renderModels(const std::vector<Model> &models, const std::vector<Light> &lights, const Camera &camera)
{
	std::vector<const Model *> opaque, transparent;
	for (const Model &m : models)
		(m.transparent ? transparent : opaque).push_back(&m);

	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
	for (const Model *m : opaque)
	{
		renderModel(*m, lights, camera);
	}

	glDepthMask(GL_FALSE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glm::vec3 cameraPos = camera.position;
	auto sortFunc = [&cameraPos](const Model *a, const Model *b)
	{
		float distA = glm::length(cameraPos - glm::vec3(a->modelMatrix[3]));
		float distB = glm::length(cameraPos - glm::vec3(b->modelMatrix[3]));
		return distA > distB;
	};
	std::sort(transparent.begin(), transparent.end(), sortFunc);
	for (const Model *m : transparent)
	{
		renderModel(*m, lights, camera);
	}
	glDepthMask(GL_TRUE);
}
