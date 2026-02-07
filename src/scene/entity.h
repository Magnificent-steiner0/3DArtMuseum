#ifndef ENTITY_H
#define ENTITY_H

#include "../render/mesh.h"
#include "../render/material.h"
#include "transform.h"
#include "../core/shader.h"

class Entity
{
public:
    Transform transform;
    Mesh* mesh;
    Material material;

    Entity(Mesh* m, Material mat = Material(), Transform trans = Transform())
        : mesh(m), material(mat), transform(trans)
    {
    }

    void render(Shader& shader)
    {
        shader.use();
        material.setMaterialProperties(shader);
        shader.setMat4("model", transform.getModelMatrix());
        mesh->draw();
    }
};

#endif
