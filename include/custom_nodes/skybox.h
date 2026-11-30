#ifndef SKYBOX_H
#define SKYBOX_H
#include <sg_node.h>
class Skybox : public SGNode
{
private:
    static const glm::mat4 SKYBOX_TRANSFORMS[6];
    const Mesh *m_planeMesh;
    const Material *m_materials[6];

    float m_distance;

public:
    glm::vec3 position;
    Skybox(const Mesh *planeMesh, const Material *materials[6], std::string name = "Unnamed Skybox Node", float distance = 50.0f);
    Skybox(const Mesh *planeMesh, const Shader *shader, const Texture *texture, std::string name = "Unnamed Skybox Node", float distance = 50.0f);
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;
    void setMaterial(int index, Material *material);
};

#endif