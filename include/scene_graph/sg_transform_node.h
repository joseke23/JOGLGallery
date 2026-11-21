#ifndef SG_TRANSFORM_NODE
#define SG_TRANSFORM_NODE
#include <sg_node.h>
class SGTransformNode : public SGNode
{
public:
    glm::mat4 transform;
    SGTransformNode(glm::mat4 transform = glm::mat4(1.0f));
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
};
#endif