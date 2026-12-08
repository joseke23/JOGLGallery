#ifndef SKYBOX_H
#define SKYBOX_H
#include <sg_node.h>
class Skybox : public SGNode
{
private:
    static const glm::mat4 SKYBOX_TRANSFORMS[6];
    const Mesh *m_planeMesh;
    Material *m_materials[6];
    const Shader *m_shader;

    float m_distance;

public:
    glm::vec3 position;
    Skybox(const Mesh *planeMesh, const Shader *shader, const Texture *texture, std::string name = "Unnamed Skybox Node", float distance = 50.0f);
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;
    void changeTex(const Texture *texture);
};

#endif