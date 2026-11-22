#ifndef SG_LIGHT_NODE
#define SG_LIGHT_NODE
#include <sg_node.h>
class SGLightNode : public SGNode
{
public:
    SGLightNode(Light light = Light(), std::string nodeName = "Unnamed Light Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;

protected:
    Light light;
};
#endif