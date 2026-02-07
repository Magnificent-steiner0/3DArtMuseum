#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <memory>

#include "core/shader.h"
#include "core/camera.h"
#include "core/input.h"
#include "core/time.h"
#include "render/mesh.h"
#include "render/geometry.h"
#include "render/material.h"
#include "render/pointLight.h"
#include "scene/transform.h"
#include "scene/entity.h"
#include "scene/scene.h"
#include "scene/roomBuilder.h"
#include "scene/interactable.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

enum ShadingMode
{
    PHONG,
    GOURAUD
};

ShadingMode currentShadingMode = PHONG;
std::vector<Interactable> interactables;

Interactable* findInteractableInFront(Camera& camera)
{
    for (auto& interactable : interactables)
    {
        if (interactable.isInRange(camera.Position) && 
            interactable.isInFront(camera.Position, -camera.Front))
        {
            return &interactable;
        }
    }
    return nullptr;
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Art Museum Gallery", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    Shader phongShader("shaders/phong/vertexShaderForPhongShading.vs", "shaders/phong/fragmentShaderForPhongShading.fs");
    Shader gouraudShader("shaders/gouraud/vertexShaderForGouraudShading.vs", "shaders/gouraud/fragmentShaderForGouraudShading.fs");

    Camera camera(glm::vec3(0.0f, 2.0f, 20.0f));
    Input::initialize(&camera, SCR_WIDTH, SCR_HEIGHT);

    glfwSetCursorPosCallback(window, Input::mouse_callback);
    glfwSetScrollCallback(window, Input::scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    PointLight pointLight(
        0.0f, 5.5f, 0.0f,
        0.3f, 0.3f, 0.3f,
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, 0.07f, 0.017f, 0
    );

    Scene scene(&camera, &pointLight);

    Mesh cubeMesh;
    cubeMesh.setupMesh(Geometry::createCube());

    Mesh planeMesh;
    planeMesh.setupMesh(Geometry::createPlane());

    std::vector<float> sphereVertices;
    std::vector<unsigned int> sphereIndices;
    Geometry::createSphere(sphereVertices, sphereIndices, 0.5f, 36, 18);
    Mesh sphereMesh;
    sphereMesh.setupMesh(sphereVertices, sphereIndices);

    Material floorMaterial(
        glm::vec3(0.2f, 0.2f, 0.2f),
        glm::vec3(0.5f, 0.5f, 0.5f),
        glm::vec3(0.3f, 0.3f, 0.3f),
        16.0f
    );

    Material ceilingMaterial(
        glm::vec3(0.3f, 0.3f, 0.3f),
        glm::vec3(0.7f, 0.7f, 0.7f),
        glm::vec3(0.2f, 0.2f, 0.2f),
        8.0f
    );

    Material wallMaterial(
        glm::vec3(0.3f, 0.25f, 0.2f),
        glm::vec3(0.8f, 0.7f, 0.6f),
        glm::vec3(0.1f, 0.1f, 0.1f),
        4.0f
    );

    Material doorMaterial(
        glm::vec3(0.25f, 0.15f, 0.1f),
        glm::vec3(0.5f, 0.3f, 0.2f),
        glm::vec3(0.2f, 0.2f, 0.2f),
        8.0f
    );

    createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
        glm::vec3(0.0f, 0.0f, 0.0f), 40.0f, 30.0f, 6.0f, WALL_NORTH | WALL_SOUTH | WALL_WEST);

    createDoorway(scene, cubeMesh, wallMaterial,
        glm::vec3(20.0f, 3.0f, 0.0f), 30.0f, 6.0f, 0.2f, 5.0f, 6.0f, false);

    createCorridor(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
        glm::vec3(20.0f, 0.0f, 0.0f), glm::vec3(35.0f, 0.0f, 0.0f), 5.0f, 6.0f);

    createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
        glm::vec3(45.0f, 0.0f, 0.0f), 20.0f, 20.0f, 6.0f, WALL_NORTH | WALL_SOUTH | WALL_EAST);

    createDoorway(scene, cubeMesh, wallMaterial,
        glm::vec3(35.0f, 3.0f, 0.0f), 20.0f, 6.0f, 0.2f, 3.5f, 5.5f, false);
    
    auto door1 = createDoor(scene, cubeMesh, doorMaterial,
        glm::vec3(35.1f, 2.75f, 0.0f), 3.4f, 5.5f, 0.15f, true);
    interactables.push_back(Interactable(door1, glm::vec3(35.0f, 2.75f, 0.0f), "Side Gallery Door"));
    interactables.back().setDoorProperties(90.0f, 0.0f, glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(35.1f, 2.75f, -1.7f));

    Material cubeMaterial(
        glm::vec3(0.2f, 0.3f, 0.5f),
        glm::vec3(0.5f, 0.6f, 0.8f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        32.0f
    );
    Transform cubeTransform(glm::vec3(-8.0f, 1.0f, -8.0f), glm::vec3(0.0f, 45.0f, 0.0f), glm::vec3(2.0f));
    auto cube = std::make_shared<Entity>(&cubeMesh, cubeMaterial, cubeTransform);
    scene.addEntity(cube);

    Material sphereMaterial(
        glm::vec3(0.5f, 0.2f, 0.2f),
        glm::vec3(0.8f, 0.3f, 0.3f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        64.0f
    );
    Transform sphereTransform(glm::vec3(8.0f, 1.25f, -8.0f), glm::vec3(0.0f), glm::vec3(2.5f));
    auto sphere = std::make_shared<Entity>(&sphereMesh, sphereMaterial, sphereTransform);
    scene.addEntity(sphere);

    Material benchMaterial(
        glm::vec3(0.3f, 0.2f, 0.1f),
        glm::vec3(0.6f, 0.4f, 0.2f),
        glm::vec3(0.3f, 0.3f, 0.3f),
        16.0f
    );
    Transform benchTransform(glm::vec3(0.0f, 0.3f, 8.0f), glm::vec3(0.0f), glm::vec3(4.0f, 0.6f, 1.2f));
    auto bench = std::make_shared<Entity>(&cubeMesh, benchMaterial, benchTransform);
    scene.addEntity(bench);

    Material pedestalMaterial(
        glm::vec3(0.4f, 0.4f, 0.4f),
        glm::vec3(0.7f, 0.7f, 0.7f),
        glm::vec3(0.5f, 0.5f, 0.5f),
        32.0f
    );
    Transform pedestal1Transform(glm::vec3(-12.0f, 0.75f, -10.0f), glm::vec3(0.0f), glm::vec3(1.2f, 1.5f, 1.2f));
    auto pedestal1 = std::make_shared<Entity>(&cubeMesh, pedestalMaterial, pedestal1Transform);
    scene.addEntity(pedestal1);

    Transform pedestal2Transform(glm::vec3(12.0f, 0.75f, -10.0f), glm::vec3(0.0f), glm::vec3(1.2f, 1.5f, 1.2f));
    auto pedestal2 = std::make_shared<Entity>(&cubeMesh, pedestalMaterial, pedestal2Transform);
    scene.addEntity(pedestal2);

    Transform pedestal3Transform(glm::vec3(-12.0f, 0.75f, 10.0f), glm::vec3(0.0f), glm::vec3(1.2f, 1.5f, 1.2f));
    auto pedestal3 = std::make_shared<Entity>(&cubeMesh, pedestalMaterial, pedestal3Transform);
    scene.addEntity(pedestal3);

    Transform pedestal4Transform(glm::vec3(12.0f, 0.75f, 10.0f), glm::vec3(0.0f), glm::vec3(1.2f, 1.5f, 1.2f));
    auto pedestal4 = std::make_shared<Entity>(&cubeMesh, pedestalMaterial, pedestal4Transform);
    scene.addEntity(pedestal4);

    std::cout << "=== Art Museum Gallery Controls ===" << std::endl;
    std::cout << "W/A/S/D - Move camera" << std::endl;
    std::cout << "Mouse - Look around" << std::endl;
    std::cout << "E - Interact with objects (doors, etc.)" << std::endl;
    std::cout << "1 - Phong Shading" << std::endl;
    std::cout << "2 - Gouraud Shading" << std::endl;
    std::cout << "ESC - Exit" << std::endl;
    std::cout << "====================================" << std::endl;

    bool eKeyPressed = false;

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        Time::update(currentFrame);

        Input::processInput(window, Time::getDeltaTime());

        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
        {
            currentShadingMode = PHONG;
        }
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        {
            currentShadingMode = GOURAUD;
        }

        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        {
            if (!eKeyPressed)
            {
                eKeyPressed = true;
                Interactable* target = findInteractableInFront(camera);
                if (target)
                {
                    target->interact();
                    std::cout << "Interacted with: " << target->name 
                              << (target->isOpen ? " (Opened)" : " (Closed)") << std::endl;
                }
                else
                {
                    std::cout << "No interactable object in front" << std::endl;
                }
            }
        }
        else
        {
            eKeyPressed = false;
        }

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (currentShadingMode == PHONG)
        {
            scene.render(phongShader);
        }
        else
        {
            scene.render(gouraudShader);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
