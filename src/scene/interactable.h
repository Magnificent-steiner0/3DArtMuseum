#ifndef INTERACTABLE_H
#define INTERACTABLE_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <string>
#include <functional>
#include "entity.h"

class Interactable
{
public:
    std::shared_ptr<Entity> entity;
    glm::vec3 position;
    glm::vec3 hingePoint;
    std::string name;
    bool isOpen;
    float openAngle;
    float closeAngle;
    glm::vec3 rotationAxis;
    std::function<void()> onInteract;

    Interactable(std::shared_ptr<Entity> ent, glm::vec3 pos, const std::string& n)
        : entity(ent), position(pos), hingePoint(pos), name(n), isOpen(false), 
          openAngle(90.0f), closeAngle(0.0f), rotationAxis(0.0f, 1.0f, 0.0f)
    {
    }

    void setDoorProperties(float open, float close, glm::vec3 axis, glm::vec3 hinge = glm::vec3(0.0f))
    {
        openAngle = open;
        closeAngle = close;
        rotationAxis = axis;
        if (glm::length(hinge) > 0.001f)
            hingePoint = hinge;
        else
            hingePoint = position;
    }

    void interact()
    {
        if (onInteract)
        {
            onInteract();
        }
        else
        {
            toggleDoor();
        }
    }

    void toggleDoor()
    {
        isOpen = !isOpen;
        float targetAngle = isOpen ? openAngle : closeAngle;
        
        glm::vec3 doorCenter = entity->transform.position;
        glm::vec3 offset = doorCenter - hingePoint;
        
        float currentAngleRad = glm::radians(entity->transform.rotation.y);
        float targetAngleRad = glm::radians(targetAngle);
        float deltaAngle = targetAngleRad - currentAngleRad;
        
        glm::mat4 rotationMatrix = glm::rotate(glm::mat4(1.0f), deltaAngle, rotationAxis);
        glm::vec4 rotatedOffset = rotationMatrix * glm::vec4(offset, 0.0f);
        
        entity->transform.position = hingePoint + glm::vec3(rotatedOffset);
        entity->transform.rotation.y = targetAngle;
    }

    bool isInRange(const glm::vec3& cameraPos, float maxDistance = 5.0f)
    {
        float distance = glm::length(cameraPos - position);
        return distance <= maxDistance;
    }

    bool isInFront(const glm::vec3& cameraPos, const glm::vec3& cameraFront, float dotThreshold = 0.7f)
    {
        glm::vec3 toObject = glm::normalize(position - cameraPos);
        float dotProduct = glm::dot(cameraFront, toObject);
        return dotProduct > dotThreshold;
    }
};

#endif
