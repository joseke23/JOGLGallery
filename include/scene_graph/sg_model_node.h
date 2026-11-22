#ifndef SG_MODEL_NODE
#define SG_MODEL_NODE
#include <sg_node.h>
class SGModelNode : public SGNode
{
public:
    SGModelNode(Model model, std::string nodeName = "Unnamed Model Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;

    Model model;
};
#endif