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
        // Set model matrix
        glm::mat4 model = transform.getModelMatrix();
        shader.setMat4("model", model);
        
        // Set material properties
        material.setUniforms(shader);

        if (material.hasTexture)
        {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, material.diffuseMap);
            shader.setInt("material.diffuseMap", 0);
        }
        
        // Draw the mesh
        mesh->draw();

        if (material.hasTexture)
        {
            glBindTexture(GL_TEXTURE_2D, 0); // unbind texture after drawing
        }
    }
};

#endif
