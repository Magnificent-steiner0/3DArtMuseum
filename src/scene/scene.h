#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include <memory>
#include "entity.h"
#include "../core/camera.h"
#include "../render/pointLight.h"
#include "../core/shader.h"

class Scene
{
public:
    std::vector<std::shared_ptr<Entity>> entities;
    Camera* camera;
    PointLight* pointLight;

    Scene(Camera* cam, PointLight* light)
        : camera(cam), pointLight(light)
    {
    }

    void addEntity(std::shared_ptr<Entity> entity)
    {
        entities.push_back(entity);
    }

    void render(Shader& shader)
    {
        shader.use();
        
        glm::mat4 view = camera->GetViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(camera->Zoom), 800.0f / 600.0f, 0.1f, 100.0f);
        
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        shader.setVec3("viewPos", camera->Position);
        
        if (pointLight != nullptr)
        {
            pointLight->setUpPointLight(shader);
        }
        
        for (auto& entity : entities)
        {
            entity->render(shader);
        }
    }
};

#endif
