#ifndef SG_TRANSFORM_NODE
#define SG_TRANSFORM_NODE
#include <sg_node.h>
class SGTransformNode : public SGNode
{
public:
    glm::mat4 transform;
    SGTransformNode(glm::mat4 transform = glm::mat4(1.0f), std::string nodeName = "Unnamed Transform Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;

    void translate(glm::vec3 translation);
    void scale(glm::vec3 scale);
    void rotate(glm::vec3 eulerAngles);

    glm::vec3 getPosition() const;
};
#endif