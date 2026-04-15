#ifndef MATERIAL_H
#define MATERIAL_H

#include <glm/glm.hpp>
#include "../core/shader.h"

class Material
{
public:
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;
    unsigned int diffuseMap;
    bool hasTexture;
    int blendMode;

    Material(glm::vec3 amb = glm::vec3(0.2f, 0.2f, 0.2f),
             glm::vec3 diff = glm::vec3(0.8f, 0.8f, 0.8f),
             glm::vec3 spec = glm::vec3(1.0f, 1.0f, 1.0f),
             float shine = 32.0f,
             unsigned int tex = 0,
             bool hasTex = false,
             int bMode = 0)
        : ambient(amb), diffuse(diff), specular(spec), shininess(shine), diffuseMap(tex), hasTexture(hasTex), blendMode(bMode)
    {
    }

    void setUniforms(Shader& shader) const
    {
        shader.setVec3("material.ambient", ambient);
        shader.setVec3("material.diffuse", diffuse);
        shader.setVec3("material.specular", specular);
        shader.setFloat("material.shininess", shininess);
        shader.setBool("material.hasTexture", hasTexture);
        shader.setInt("blendMode", blendMode);
    }
};

#endif
