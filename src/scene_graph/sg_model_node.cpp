#include "sg_model_node.h"

SGModelNode::SGModelNode(Model model, std::string nodeName)
	: SGNode(nodeName), model(model)
{
}

void SGModelNode::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	models.push_back(Model(model.mesh, model.material, parentTransform * model.modelMatrix, model.transparent));
	SGNode::traverse(parentTransform, models, lights);
}

void SGModelNode::print()
{
	// TODO
}
