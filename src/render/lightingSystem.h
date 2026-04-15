#ifndef LIGHTINGSYSTEM_H
#define LIGHTINGSYSTEM_H

#include <glm/glm.hpp>
#include <vector>
#include "pointLight.h"
#include "../core/shader.h"

struct DirectionalLight
{
    glm::vec3 direction;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    bool enabled;

    DirectionalLight(glm::vec3 dir = glm::vec3(-0.2f, -1.0f, -0.3f),
                     glm::vec3 amb = glm::vec3(0.2f, 0.2f, 0.2f),
                     glm::vec3 diff = glm::vec3(0.5f, 0.5f, 0.5f),
                     glm::vec3 spec = glm::vec3(0.3f, 0.3f, 0.3f))
        : direction(dir), ambient(amb), diffuse(diff), specular(spec), enabled(true) {}

    void sendToShader(Shader& shader) const
    {
        shader.setVec3("dirLight.direction", direction);
        shader.setVec3("dirLight.ambient", enabled ? ambient : glm::vec3(0.0f));
        shader.setVec3("dirLight.diffuse", enabled ? diffuse : glm::vec3(0.0f));
        shader.setVec3("dirLight.specular", enabled ? specular : glm::vec3(0.0f));
    }
};

struct SpotLight
{
    glm::vec3 position;
    glm::vec3 direction;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float cutOff;
    float constant;
    float linear;
    float quadratic;
    bool enabled;

    SpotLight(glm::vec3 pos = glm::vec3(0.0f, 5.0f, 0.0f),
              glm::vec3 dir = glm::vec3(0.0f, -1.0f, 0.0f),
              glm::vec3 amb = glm::vec3(0.1f, 0.1f, 0.1f),
              glm::vec3 diff = glm::vec3(1.0f, 1.0f, 1.0f),
              glm::vec3 spec = glm::vec3(1.0f, 1.0f, 1.0f),
              float cut = 25.0f,
              float c = 1.0f,
              float l = 0.09f,
              float q = 0.032f)
        : position(pos), direction(dir), ambient(amb), diffuse(diff), specular(spec),
          cutOff(cut), constant(c), linear(l), quadratic(q), enabled(true) {}

    void sendToShader(Shader& shader, int index) const
    {
        std::string name = "spotLights[" + std::to_string(index) + "]";
        shader.setVec3(name + ".position", position);
        shader.setVec3(name + ".direction", direction);
        shader.setVec3(name + ".ambient", enabled ? ambient : glm::vec3(0.0f));
        shader.setVec3(name + ".diffuse", enabled ? diffuse : glm::vec3(0.0f));
        shader.setVec3(name + ".specular", enabled ? specular : glm::vec3(0.0f));
        shader.setFloat(name + ".cutOff", glm::cos(glm::radians(cutOff)));
        shader.setFloat(name + ".constant", constant);
        shader.setFloat(name + ".linear", linear);
        shader.setFloat(name + ".quadratic", quadratic);
    }
};

class LightingSystem
{
public:
    DirectionalLight directionalLight;
    std::vector<PointLight> pointLights;
    std::vector<SpotLight> spotLights;
    
    bool ambientEnabled;
    bool diffuseEnabled;
    bool specularEnabled;

    LightingSystem()
        : ambientEnabled(true), diffuseEnabled(true), specularEnabled(true)
    {
        setupDefaultLights();
    }

    void setupDefaultLights()
    {
        directionalLight = DirectionalLight(
            glm::vec3(-0.5f, -1.0f, -0.2f),
            glm::vec3(0.1f, 0.1f, 0.1f),    // Weaker ambient for indoor daylight
            glm::vec3(0.3f, 0.3f, 0.25f),   // Weaker, slightly warm sun color
            glm::vec3(0.4f, 0.4f, 0.4f)     // Weaker specular sunlight
        );

        pointLights.clear();
        
        pointLights.push_back(PointLight(
            -15.0f, 12.0f, -50.0f, 
            0.3f, 0.3f, 0.3f,
            0.9f, 0.9f, 0.9f,
            1.0f, 1.0f, 1.0f,
            1.0f, 0.022f, 0.0019f, 0 // Inner large museum lights
        ));

        pointLights.push_back(PointLight(
            0.0f, 12.0f, -170.0f, // Center of new large museum Main Hall
            0.4f, 0.4f, 0.4f,
            0.9f, 0.9f, 0.9f,
            0.9f, 0.9f, 0.9f,
            1.0f, 0.007f, 0.0002f, 1 // Very broad range
        ));

        pointLights.push_back(PointLight(
            60.0f, 12.0f, -200.0f, // Center of new large museum Side Wing
            0.4f, 0.4f, 0.4f,
            0.9f, 0.9f, 0.9f,
            0.9f, 0.9f, 0.9f,
            1.0f, 0.007f, 0.0002f, 2
        ));

        spotLights.clear();

        // 1. Globe spotlight: globe is at (0, 4.5, -170). Ceiling height is 14.9.
        spotLights.push_back(SpotLight(
            glm::vec3(0.0f, 14.9f, -170.0f),  // shining straight down from ceiling onto the globe
            glm::vec3(0.0f, -1.0f, 0.0f),
            glm::vec3(0.1f, 0.1f, 0.1f),
            glm::vec3(1.8f, 1.8f, 1.6f),
            glm::vec3(1.0f, 1.0f, 1.0f),
            35.0f,
            1.0f, 0.022f, 0.0019f
        ));

        // 2. Boat spotlight: boat is at (60, 3.5, -200). Ceiling height is 14.9.
        spotLights.push_back(SpotLight(
            glm::vec3(60.0f, 14.9f, -200.0f),  // shining straight down from ceiling onto the boat
            glm::vec3(0.0f, -1.0f, 0.0f),
            glm::vec3(0.1f, 0.1f, 0.1f),
            glm::vec3(1.8f, 1.8f, 1.6f),
            glm::vec3(1.0f, 1.0f, 1.0f),
            35.0f,
            1.0f, 0.022f, 0.0019f
        ));
    }

    void sendToShader(Shader& shader) const
    {
        directionalLight.sendToShader(shader);

        shader.setInt("numPointLights", static_cast<int>(pointLights.size()));
        for (size_t i = 0; i < pointLights.size(); i++)
        {
            pointLights[i].setUpPointLight(shader);
        }

        shader.setInt("numSpotLights", static_cast<int>(spotLights.size()));
        for (size_t i = 0; i < spotLights.size(); i++)
        {
            spotLights[i].sendToShader(shader, i);
        }

        shader.setBool("componentsEnabled.ambient", ambientEnabled);
        shader.setBool("componentsEnabled.diffuse", diffuseEnabled);
        shader.setBool("componentsEnabled.specular", specularEnabled);
    }

    void toggleDirectionalLight()
    {
        directionalLight.enabled = !directionalLight.enabled;
    }

    void togglePointLights()
    {
        bool currentState = arePointLightsEnabled();
        for (auto& light : pointLights)
        {
            if (currentState)
                light.turnOff();
            else
                light.turnOn();
        }
    }

    void toggleSpotLight()
    {
        for (auto& light : spotLights)
        {
            light.enabled = !light.enabled;
        }
    }

    void toggleAmbient()
    {
        ambientEnabled = !ambientEnabled;
    }

    void toggleDiffuse()
    {
        diffuseEnabled = !diffuseEnabled;
    }

    void toggleSpecular()
    {
        specularEnabled = !specularEnabled;
    }

    bool arePointLightsEnabled() const
    {
        if (pointLights.empty()) return false;
        return pointLights[0].isOn();
    }
};

#endif
