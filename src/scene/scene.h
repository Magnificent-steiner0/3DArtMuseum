#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include <memory>
#include "entity.h"
#include "../core/camera.h"
#include "../render/lightingSystem.h"
#include "../core/shader.h"

class Scene
{
public:
    std::vector<std::shared_ptr<Entity>> entities;
    Camera* camera;
    LightingSystem* lightingSystem;

    Scene(Camera* cam, LightingSystem* lighting = nullptr)
        : camera(cam), lightingSystem(lighting)
    {
    }

    void addEntity(std::shared_ptr<Entity> entity)
    {
        entities.push_back(entity);
    }

    void render(Shader& shader, float aspectRatio = 800.0f / 600.0f)
    {
        shader.use();
        
        glm::mat4 view = camera->GetViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(camera->Zoom), aspectRatio, 0.1f, 3000.0f);
        
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        shader.setVec3("viewPos", camera->Position);
        
        if (lightingSystem != nullptr)
        {
            lightingSystem->sendToShader(shader);
        }
        
        for (auto& entity : entities)
        {
            entity->render(shader);
        }
    }
};

#endif


