#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/constants.hpp>

#include <iostream>
#include <memory>
#include <chrono>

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
#include "core/viewportManager.h"
#include "scene/artworkManager.h"
#include "render/lightingSystem.h"
#include "core/customTransform.h"

#define STB_IMAGE_IMPLEMENTATION
#include "core/stb_image.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;
bool isFullScreen = false;
int windowedWidth = SCR_WIDTH;
int windowedHeight = SCR_HEIGHT;
int windowedX = 100;
int windowedY = 100;

ViewportManager* g_viewportManager = nullptr;

void viewport_mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (g_viewportManager != nullptr)
    {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        g_viewportManager->handleMouseButton(button, action, xpos, ypos);
    }
}

void viewport_cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (g_viewportManager != nullptr)
    {
        g_viewportManager->handleMouseMove(xpos, ypos);
    }
}

void viewport_scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    if (g_viewportManager != nullptr && g_viewportManager->currentMode == QUAD_VIEW)
    {
        g_viewportManager->handleMouseScroll(yoffset);
    }
    else
    {
        Input::scroll_callback(window, xoffset, yoffset);
    }
}

enum ShadingMode
{
    PHONG,
    GOURAUD
};

ShadingMode currentShadingMode = PHONG;
std::vector<Interactable> interactables;

Interactable* findInteractableInFront(Camera& camera)
{
    Interactable* best = nullptr;
    float bestScore = -1.0f;

    for (auto& interactable : interactables)
    {
        float maxDistance = 7.5f;
        float dotThreshold = 0.7f;

        if (interactable.name == "Sword Wall Showcase")
        {
            maxDistance = 14.0f;
            dotThreshold = 0.5f;
        }

        if (interactable.isInRange(camera.Position, maxDistance) && 
            interactable.isInFront(camera.Position, -camera.Front, dotThreshold))
        {
            float dist = glm::length(camera.Position - interactable.position);
            glm::vec3 toObj = glm::normalize(interactable.position - camera.Position);
            float facing = glm::dot(-camera.Front, toObj);

            // prioritize what the camera is actually looking at, then closeness
            float score = facing * 2.0f - dist * 0.05f;
            if (score > bestScore)
            {
                bestScore = score;
                best = &interactable;
            }
        }
    }
    return best;
}

void checkAutoDoors(Camera& camera)
{
    float activationDistance = 15.0f;
    for (auto& interactable : interactables)
    {
        if (interactable.name == "Auto Left Door" || interactable.name == "Auto Right Door")
        {
            bool inRange = interactable.isInRange(camera.Position, activationDistance);
            if (inRange && !interactable.isOpen)
            {
                interactable.toggleDoor();
            }
            else if (!inRange && interactable.isOpen)
            {
                interactable.toggleDoor();
            }
        }
    }
}

struct WaterDrop {
    std::shared_ptr<Entity> entity;
    glm::vec3 velocity;
    glm::vec3 baseVelocity;
    glm::vec3 basePos;
};

struct SwordAnimPiece {
    std::shared_ptr<Entity> entity;
    Transform restTransform;
};

struct SwordRig {
    std::string name;
    glm::vec3 restCenter;
    std::vector<SwordAnimPiece> pieces;
    float phaseOffset;
};

struct WeaponShowcase {
    std::string name;
    glm::vec3 restCenter;
    std::vector<SwordAnimPiece> pieces;
    bool isAxe;
    bool animating;
    float animTime;
    glm::vec3 anchorPos;
    glm::vec3 anchorLook;
    glm::vec3 anchorRight;
    glm::vec3 anchorUp;
};

std::vector<std::shared_ptr<Entity>> sailboatPartsList;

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
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Shader phongShader("shaders/phong/vertexShaderForPhongShading.vs", "shaders/phong/fragmentShaderForPhongShading.fs");
    Shader gouraudShader("shaders/gouraud/vertexShaderForGouraudShading.vs", "shaders/gouraud/fragmentShaderForGouraudShading.fs");

    Camera camera(glm::vec3(0.0f, 2.0f, -110.0f)); // Start in the new museum
    Input::initialize(&camera, SCR_WIDTH, SCR_HEIGHT);

    glfwSetCursorPosCallback(window, Input::mouse_callback);
    glfwSetScrollCallback(window, viewport_scroll_callback);
    glfwSetMouseButtonCallback(window, viewport_mouse_button_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    Mesh cubeMesh;
    cubeMesh.setupMesh(Geometry::createCube());

    Mesh planeMesh;
    planeMesh.setupMesh(Geometry::createPlane());

    Mesh groundPlaneMesh;
    groundPlaneMesh.setupMesh(Geometry::createPlane(500.0f, 500.0f));

    std::vector<float> cylinderVertices;
    std::vector<unsigned int> cylinderIndices;
    Geometry::createCylinder(cylinderVertices, cylinderIndices, 0.5f, 1.0f, 36);
    Mesh cylinderMesh;
    cylinderMesh.setupMesh(cylinderVertices, cylinderIndices);

    std::vector<float> coneVertices;
    std::vector<unsigned int> coneIndices;
    Geometry::createCone(coneVertices, coneIndices, 0.5f, 1.0f, 36);
    Mesh coneMesh;
    coneMesh.setupMesh(coneVertices, coneIndices);

    std::vector<float> sphereVertices;
    std::vector<unsigned int> sphereIndices;
    Geometry::createSphere(sphereVertices, sphereIndices, 0.5f, 36, 18);
    Mesh sphereMesh;
    sphereMesh.setupMesh(sphereVertices, sphereIndices);

    auto excludeGrass = [](float x, float z) -> bool {
        // x and z are relative to the grass object's transform, which is placed at largeMuseumOrigin + vec3(30, 0, 30).
        // Therefore, museum's local origin maps to grass space like: x_museum = x + 30.0f, z_museum = z + 30.0f.
        float mx = x + 30.0f;
        float mz = z + 30.0f;
        
        // Exclude Main Hall: width 60 (x: -30 to 30), depth 120 (z: -30 to 90). Expand by 2 for safety.
        if (mx > -32.0f && mx < 32.0f && mz > -32.0f && mz < 92.0f) return true;
        
        // Exclude Side Wing: width 60 (x: 30 to 90), depth 60 (z: -30 to 30).
        if (mx > 28.0f && mx < 92.0f && mz > -32.0f && mz < 32.0f) return true;
        
        // Exclude the street path front: x = -6 to 6, z = 90 to 170
        if (mx > -6.0f && mx < 6.0f && mz > 88.0f && mz < 172.0f) return true;

        // Exclude intersection horizontal street: x = -100 to 100, z = 162 to 178
        if (mx > -100.0f && mx < 100.0f && mz > 160.0f && mz < 180.0f) return true;

        // Exclude original museum approximately near world origin. Museum local offsets map back:
        // World: tx = x + originX + 30. wx = mx + originX. 
        // For simplicity, just ban anything that falls in world origin bounds Z>100
        float worldX = mx - 0.0f;     
        float worldZ = mz - 200.0f;  
        if (worldX > -50.0f && worldX < 70.0f && worldZ > -30.0f && worldZ < 30.0f) return true;
        
        return false;
    };

    std::vector<float> grassVertices;
    std::vector<unsigned int> grassIndices;
    Geometry::createGrass(grassVertices, grassIndices, 1000.0f, 80000, excludeGrass);
    Mesh grassMesh;
    grassMesh.setupMesh(grassVertices, grassIndices);

    Mesh pawnMesh, rookMesh, bishopMesh, queenMesh, kingMesh, dropMesh;
    std::vector<float> pV; std::vector<unsigned int> pI;
    Geometry::createProceduralPawn(pV, pI); pawnMesh.setupMesh(pV, pI);
    Geometry::createProceduralRook(pV, pI); rookMesh.setupMesh(pV, pI);
    Geometry::createProceduralBishop(pV, pI); bishopMesh.setupMesh(pV, pI);
    Geometry::createProceduralQueen(pV, pI); queenMesh.setupMesh(pV, pI);
    Geometry::createProceduralKing(pV, pI); kingMesh.setupMesh(pV, pI);
    Geometry::createProceduralWaterDrop(pV, pI); dropMesh.setupMesh(pV, pI);

    Mesh fractalTreeMesh;
    Mesh fractalLeavesMesh;
    std::vector<float> treeV, leavesV;
    std::vector<unsigned int> treeI, leavesI;
    Geometry::createFractalTree(treeV, treeI, leavesV, leavesI, 4, 0.4f, 4.0f); // Depth 4 creates 256 tips (* 4 leaves = 1,024 leaves)
    fractalTreeMesh.setupMesh(treeV, treeI);
    fractalLeavesMesh.setupMesh(leavesV, leavesI);

    Mesh bustMesh;
    std::vector<float> bustV;
    std::vector<unsigned int> bustI;
    if(Geometry::loadOBJ("3d_objects/hercule_bust.obj", bustV, bustI)) {
        bustMesh.setupMesh(bustV, bustI);
    } else {
        std::cerr << "Failed to load hercule_bust.obj" << std::endl;
    }

    LightingSystem lightingSystem;

    Scene scene(&camera, &lightingSystem);

    // Independent weapon showcase animation state (3 swords + 1 axe)
    std::vector<WeaponShowcase> weaponShowcases;

    // Build modern huge L-shaped museum behind the original one (shifted to avoid overlap)
    unsigned int newTexFloor = TextureLoader::loadTexture("textures/large_museum_floor.png");
    unsigned int newTexWallIn = TextureLoader::loadTexture("textures/large_museum_inside_wall.png");
    unsigned int newTexWallOut = TextureLoader::loadTexture("textures/large_museum_outside_wall.png");
    unsigned int newTexStreet = TextureLoader::loadTexture("textures/street.png");
    unsigned int newTexDoorL = TextureLoader::loadTexture("textures/opening_door_left_texture.png");
    unsigned int newTexDoorR = TextureLoader::loadTexture("textures/opening_door_right_texture.png");

    unsigned int texTrunk = TextureLoader::loadTexture("textures/trunk.png");
    unsigned int texLeaves = TextureLoader::loadTexture("textures/leaves.png");
    unsigned int texGrass = TextureLoader::loadTexture("textures/grass.png");

    Material treeMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.1f), 16.0f, texTrunk, true);
    Material leafMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.2f), 8.0f, texLeaves, true);

    // Put it much further behind the starting museum
    glm::vec3 largeMuseumOrigin(0.0f, 0.0f, -200.0f);
    createLargeMuseum(scene, cubeMesh, planeMesh, cylinderMesh, coneMesh, sphereMesh,
                      fractalTreeMesh, fractalLeavesMesh, treeMat, leafMat, groundPlaneMesh,
                      largeMuseumOrigin,
                      newTexFloor, newTexWallIn, newTexWallOut, 0, newTexDoorL, newTexDoorR, newTexStreet, texGrass);
                      
    Material autoDoorLMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.2f), 32.0f, newTexDoorL, true);
    Material autoDoorRMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.2f), 32.0f, newTexDoorR, true);

    auto leftAutoDoor = createDoor(scene, cubeMesh, autoDoorLMat,
                                   largeMuseumOrigin + glm::vec3(-2.0f, 4.0f, 90.0f), 4.0f, 8.0f, 0.2f, false);
    interactables.push_back(Interactable(leftAutoDoor, largeMuseumOrigin + glm::vec3(-2.0f, 4.0f, 90.0f), "Auto Left Door"));
    interactables.back().setDoorProperties(90.0f, 0.0f, glm::vec3(0.0f, 1.0f, 0.0f), largeMuseumOrigin + glm::vec3(-4.0f, 4.0f, 90.0f));

    auto rightAutoDoor = createDoor(scene, cubeMesh, autoDoorRMat,
                                    largeMuseumOrigin + glm::vec3(2.0f, 4.0f, 90.0f), 4.0f, 8.0f, 0.2f, false);
    interactables.push_back(Interactable(rightAutoDoor, largeMuseumOrigin + glm::vec3(2.0f, 4.0f, 90.0f), "Auto Right Door"));
    interactables.back().setDoorProperties(-90.0f, 0.0f, glm::vec3(0.0f, 1.0f, 0.0f), largeMuseumOrigin + glm::vec3(4.0f, 4.0f, 90.0f));

    Material freshGrassMat(glm::vec3(0.5f), glm::vec3(0.8f), glm::vec3(0.1f), 1.0f, texGrass, true);
    Transform grassTrans(largeMuseumOrigin + glm::vec3(30.0f, 0.0f, 30.0f), glm::vec3(0.0f), glm::vec3(1.0f));
    scene.addEntity(std::make_shared<Entity>(&grassMesh, freshGrassMat, grassTrans));

    ViewportManager viewportManager(&camera, SCR_WIDTH, SCR_HEIGHT);
    g_viewportManager = &viewportManager;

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

    unsigned int earthTexId = TextureLoader::loadTexture("artworks/12_sphere_world-map-atlas.jpg");
    Material globeMaterial(
        glm::vec3(0.8f),
        glm::vec3(1.0f),
        glm::vec3(0.3f),
        64.0f,
        earthTexId,
        true
    );
    
    // The globe balances on top of the pedestal since the vertical hand is removed.
    // Lowered Y coordinate down from 7.5 to 4.5
    Transform sphereTransform(glm::vec3(0.0f, 4.5f, -170.0f), glm::vec3(0.0f), glm::vec3(3.0f));
    auto globeEntity = std::make_shared<Entity>(&sphereMesh, globeMaterial, sphereTransform);
    scene.addEntity(globeEntity);
    
    // Globe should be interactable with rotations
    interactables.push_back(Interactable(globeEntity, glm::vec3(0.0f, 4.5f, -170.0f), "World Globe On Abstract Sculpture", ROTATABLE_OBJECT));
    interactables.back().setRotatableProperties(45.0f, glm::vec3(0.0f, 1.0f, 0.0f));

    // Beautiful Realistic Sailboat replacing Hercule Bust
    Mesh sailboatHullMesh;
    Mesh sailboatDeckMesh;
    Mesh sailboatSailMesh;
    std::vector<float> bV, dV, sV;
    std::vector<unsigned int> bI, dI, sI;
    
    Geometry::createSailboatHull(bV, bI);
    sailboatHullMesh.setupMesh(bV, bI);

    Geometry::createSailboatDeck(dV, dI);
    sailboatDeckMesh.setupMesh(dV, dI);

    Geometry::createSailboatSail(sV, sI);
    sailboatSailMesh.setupMesh(sV, sI);

    unsigned int texBoatHull = TextureLoader::loadTexture("textures/boat_hull.png");
    unsigned int texBoatSail = TextureLoader::loadTexture("textures/boat_sail.png");
    unsigned int texBoatDeck = TextureLoader::loadTexture("textures/boat_deck.png"); // Try loading deck
    
    // Fallbacks if png isn't found
    if (texBoatHull == 0) texBoatHull = TextureLoader::loadTexture("textures/boat_hull.jpg");
    if (texBoatSail == 0) texBoatSail = TextureLoader::loadTexture("textures/boat_sail.jpg");
    if (texBoatDeck == 0) texBoatDeck = TextureLoader::loadTexture("textures/boat_deck.jpg"); // Added fallback for boat_deck.jpg
    if (texBoatDeck == 0) texBoatDeck = TextureLoader::loadTexture("textures/trunk.png"); // Fallback to existing wood
    if (texBoatDeck == 0) texBoatDeck = texBoatHull;

    Material boatHullMat(glm::vec3(0.3f, 0.2f, 0.1f), glm::vec3(0.5f, 0.35f, 0.2f), glm::vec3(0.1f), 64.0f, texBoatHull, texBoatHull != 0);
    Material boatDeckMat(glm::vec3(0.5f, 0.4f, 0.3f), glm::vec3(0.7f, 0.6f, 0.4f), glm::vec3(0.1f), 16.0f, texBoatDeck, texBoatDeck != 0);
    Material boatSailMat(glm::vec3(0.8f, 0.8f, 0.8f), glm::vec3(0.9f, 0.9f, 0.9f), glm::vec3(0.0f), 8.0f, texBoatSail, texBoatSail != 0);
    Material mastMat(glm::vec3(0.3f, 0.2f, 0.1f), glm::vec3(0.4f, 0.3f, 0.1f), glm::vec3(0.1f), 64.0f, texBoatHull, texBoatHull != 0);

    // Assembly Transform: Reduced scale from 2.0f to 1.8f
    glm::vec3 boatAssemblyPos = largeMuseumOrigin + glm::vec3(60.0f, 3.5f, 0.0f);
    Transform boatRootTrans(boatAssemblyPos, glm::vec3(0.0f, -20.0f, 0.0f), glm::vec3(1.8f));

    // A dummy central invisible entity acts as the anchor
    // (Removed from scene, so it doesn't accidentally render as a black box)
    // Material invisibleMat(glm::vec3(0.0f), glm::vec3(0.0f), glm::vec3(0.0f), 0.0f);
    // invisibleMat.hasTexture = false;
    // auto boatRootEntity = std::make_shared<Entity>(&cubeMesh, invisibleMat, boatRootTrans);
    // scene.addEntity(boatRootEntity);

    // Assemble parts as interactive dependencies
    auto hullEnt  = std::make_shared<Entity>(&sailboatHullMesh, boatHullMat, boatRootTrans);
    auto deckEnt  = std::make_shared<Entity>(&sailboatDeckMesh, boatDeckMat, boatRootTrans);
    auto sailEnt  = std::make_shared<Entity>(&sailboatSailMesh, boatSailMat, boatRootTrans);
    
    scene.addEntity(hullEnt);
    scene.addEntity(deckEnt);
    scene.addEntity(sailEnt);
    
    // Override mast cylinder scaling natively in the geometry directly for perfection
    Mesh mastSpecificMesh;
    std::vector<float> mV; std::vector<unsigned int> mI;
    // Y center at 2.75, height 6.5 -> spans from y=-0.5 to y=6.0 (connecting solidly into the hull)
    glm::mat4 mastBaseL = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 2.75f, -0.55f));
    // Provide a strictly slight rotation to match the sail mastCurve M1, M2 vectors slightly
    mastBaseL = glm::rotate(mastBaseL, glm::radians(-2.0f), glm::vec3(1.0f, 0.0f, 0.0f)); 
    Geometry::addTransformedCylinder(mV, mI, 0.06f, 6.5f, 16, mastBaseL);
    mastSpecificMesh.setupMesh(mV, mI);
    auto betterMast = std::make_shared<Entity>(&mastSpecificMesh, mastMat, boatRootTrans);
    scene.addEntity(betterMast);
    
    sailboatPartsList.push_back(hullEnt);
    sailboatPartsList.push_back(deckEnt);
    sailboatPartsList.push_back(sailEnt);
    sailboatPartsList.push_back(betterMast);

    // Interactable target - lowered the hit-point vertically so looking directly at the hull triggers it perfectly
    glm::vec3 boatInteractPos = boatAssemblyPos - glm::vec3(0.0f, 1.5f, 0.0f);
    interactables.push_back(Interactable(hullEnt, boatInteractPos, "Realistic Sailboat", SAILBOAT_ANIMATION));

    // Chess Set Display near Hercule Bust
    unsigned int texPiece = TextureLoader::loadTexture("textures/bronze.png");
    if (texPiece == 0) texPiece = TextureLoader::loadTexture("textures/clock_face.jpg"); // Fallback
    
    unsigned int texHolder = TextureLoader::loadTexture("textures/chess_pieces_holder.png");
    unsigned int boardTex = TextureLoader::loadTexture("textures/chess_board.png");

    // Strongly tinted color (Red) to make texture blending ('b' vs 't') highly visible
    glm::vec3 tintedColor(1.0f, 0.3f, 0.3f);
    Material pieceMat(tintedColor, tintedColor, glm::vec3(0.5f), 128.0f, texPiece, true, 1);
    Material darkGreyMat(tintedColor, tintedColor, glm::vec3(0.5f), 64.0f, texPiece, true, 1); // Tinted surface, bronze texture, mode 1 by default
    Material chessBoxMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.2f), 16.0f, texHolder, true);
    Material boardMat(glm::vec3(0.8f), glm::vec3(0.8f), glm::vec3(0.2f), 32.0f, boardTex, true);

    // Chess Board Table
    glm::vec3 tablePos = largeMuseumOrigin + glm::vec3(60.0f, 1.5f, 24.0f);
    // Adjusted table size and center to eliminate the empty board gap, and removed the unused top layer (black mat)
    scene.addEntity(std::make_shared<Entity>(&cubeMesh, chessBoxMat, Transform(tablePos + glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f), glm::vec3(8.5f, 3.0f, 3.5f))));

    auto createPawn = [&](glm::vec3 pos) {
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f), glm::vec3(0.4f, 0.2f, 0.4f)))); // Base
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f, 45.0f, 0.0f), glm::vec3(0.4f, 0.2f, 0.4f)))); // Base rotated
        scene.addEntity(std::make_shared<Entity>(&coneMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.6f, 0.0f), glm::vec3(0.0f), glm::vec3(0.3f, 0.8f, 0.3f)))); // Body
        scene.addEntity(std::make_shared<Entity>(&sphereMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.125f, 0.0f), glm::vec3(0.0f), glm::vec3(0.25f)))); // Head tightly connected
    };

    auto createRook = [&](glm::vec3 pos) {
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f), glm::vec3(0.45f, 0.2f, 0.45f)))); // Base
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f, 45.0f, 0.0f), glm::vec3(0.45f, 0.2f, 0.45f)))); // Base rotated
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.65f, 0.0f), glm::vec3(0.0f, 22.5f, 0.0f), glm::vec3(0.35f, 0.9f, 0.35f)))); // Body octagonal
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.65f, 0.0f), glm::vec3(0.0f, 67.5f, 0.0f), glm::vec3(0.35f, 0.9f, 0.35f)))); // Body octagonal
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.25f, 0.0f), glm::vec3(0.0f), glm::vec3(0.4f, 0.3f, 0.4f)))); // Top 1
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.25f, 0.0f), glm::vec3(0.0f, 45.0f, 0.0f), glm::vec3(0.4f, 0.3f, 0.4f)))); // Top 2
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.5f, 0.0f), glm::vec3(0.0f), glm::vec3(0.3f, 0.2f, 0.3f)))); // Hollow center illusion
    };

    auto createKnight = [&](glm::vec3 pos) {
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f, 180.0f, 0.0f), glm::vec3(0.45f, 0.2f, 0.45f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f, 225.0f, 0.0f), glm::vec3(0.45f, 0.2f, 0.45f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.5f, 0.0f), glm::vec3(0.0f, 180.0f, 0.0f), glm::vec3(0.28f, 0.6f, 0.35f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.8f, 0.15f), glm::vec3(25.0f, 180.0f, 0.0f), glm::vec3(0.3f, 0.7f, 0.4f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.2f, 0.2f), glm::vec3(-10.0f, 180.0f, 0.0f), glm::vec3(0.28f, 0.3f, 0.6f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.0f, 0.45f), glm::vec3(-35.0f, 180.0f, 0.0f), glm::vec3(0.25f, 0.25f, 0.4f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.1f, 1.4f, 0.0f), glm::vec3(15.0f, 180.0f, 20.0f), glm::vec3(0.1f, 0.2f, 0.1f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(-0.1f, 1.4f, 0.0f), glm::vec3(15.0f, 180.0f, -20.0f), glm::vec3(0.1f, 0.2f, 0.1f))));
    };

    auto createBishop = [&](glm::vec3 pos) {
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f), glm::vec3(0.4f, 0.2f, 0.4f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f, 45.0f, 0.0f), glm::vec3(0.4f, 0.2f, 0.4f))));
        scene.addEntity(std::make_shared<Entity>(&coneMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.8f, 0.0f), glm::vec3(0.0f), glm::vec3(0.3f, 1.2f, 0.3f)))); 
        scene.addEntity(std::make_shared<Entity>(&sphereMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.55f, 0.0f), glm::vec3(0.0f), glm::vec3(0.2f, 0.35f, 0.2f))));
        scene.addEntity(std::make_shared<Entity>(&sphereMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.9f, 0.0f), glm::vec3(0.0f), glm::vec3(0.08f))));
    };

    auto createQueen = [&](glm::vec3 pos) {
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f), glm::vec3(0.45f, 0.2f, 0.45f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f, 45.0f, 0.0f), glm::vec3(0.45f, 0.2f, 0.45f))));
        scene.addEntity(std::make_shared<Entity>(&coneMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f), glm::vec3(0.3f, 1.6f, 0.3f)))); 
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.85f, 0.0f), glm::vec3(0.0f), glm::vec3(0.35f, 0.1f, 0.35f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.85f, 0.0f), glm::vec3(0.0f, 45.0f, 0.0f), glm::vec3(0.35f, 0.1f, 0.35f))));
        scene.addEntity(std::make_shared<Entity>(&sphereMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 2.05f, 0.0f), glm::vec3(0.0f), glm::vec3(0.2f))));
    };

    auto createKing = [&](glm::vec3 pos) {
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f), glm::vec3(0.45f, 0.2f, 0.45f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.0f, 45.0f, 0.0f), glm::vec3(0.45f, 0.2f, 0.45f))));
        scene.addEntity(std::make_shared<Entity>(&coneMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 1.1f, 0.0f), glm::vec3(0.0f), glm::vec3(0.3f, 1.8f, 0.3f)))); 
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 2.05f, 0.0f), glm::vec3(0.0f), glm::vec3(0.35f, 0.1f, 0.35f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 2.05f, 0.0f), glm::vec3(0.0f, 45.0f, 0.0f), glm::vec3(0.35f, 0.1f, 0.35f))));
        scene.addEntity(std::make_shared<Entity>(&sphereMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 2.15f, 0.0f), glm::vec3(0.0f), glm::vec3(0.25f, 0.15f, 0.25f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 2.4f, 0.0f), glm::vec3(0.0f), glm::vec3(0.08f, 0.25f, 0.08f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, pieceMat, Transform(pos + glm::vec3(0.0f, 2.45f, 0.0f), glm::vec3(0.0f), glm::vec3(0.2f, 0.08f, 0.08f))));
    };

    // Arrange Pieces for one side
    float squareSize = 1.0f; // Each square is 1x1
    glm::vec3 boardCorner = tablePos + glm::vec3(3.5f, 1.5f, 3.5f); // Top right of the board grid (rotated 180)
    
    // 8 Pawns in the front row
    for (int col = 0; col < 8; ++col) {
        glm::vec3 posPawn = boardCorner + glm::vec3(-col * squareSize, 0.0f, -1 * squareSize);
        createPawn(posPawn);
    }
    
    // Back row major pieces
    createRook(boardCorner + glm::vec3(-0 * squareSize, 0.0f, 0.0f));
    createKnight(boardCorner + glm::vec3(-1 * squareSize, 0.0f, 0.0f));
    createBishop(boardCorner + glm::vec3(-2 * squareSize, 0.0f, 0.0f));
    createQueen(boardCorner + glm::vec3(-3 * squareSize, 0.0f, 0.0f));
    createKing(boardCorner + glm::vec3(-4 * squareSize, 0.0f, 0.0f));
    createBishop(boardCorner + glm::vec3(-5 * squareSize, 0.0f, 0.0f));
    createKnight(boardCorner + glm::vec3(-6 * squareSize, 0.0f, 0.0f));
    createRook(boardCorner + glm::vec3(-7 * squareSize, 0.0f, 0.0f));

    // Procedural Weapons on the North (Left) Wall of the Side Wing (near Hercule)
    unsigned int texShieldRaw = TextureLoader::loadTexture("textures/shield_raw.png");
    unsigned int texSwordBlade  = TextureLoader::loadTexture("textures/sword_blade.png");
    unsigned int texSwordHandle = TextureLoader::loadTexture("textures/sword_handle.png");

    Material shieldMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.5f), 64.0f, texShieldRaw, true);
    Material swordBladeMat(glm::vec3(0.9f), glm::vec3(1.0f), glm::vec3(1.0f), 256.0f, texSwordBlade, true);
    Material swordHandleMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.5f), 64.0f, texSwordHandle, true);

    Material metalMat(glm::vec3(0.7f, 0.7f, 0.8f), glm::vec3(0.9f, 0.9f, 1.0f), glm::vec3(1.0f), 128.0f);
    Material darkWoodMat(glm::vec3(0.2f, 0.1f, 0.05f), glm::vec3(0.3f, 0.15f, 0.1f), glm::vec3(0.1f), 16.0f);
    Material goldMat(glm::vec3(0.8f, 0.6f, 0.1f), glm::vec3(1.0f, 0.8f, 0.2f), glm::vec3(1.0f), 64.0f);
    Material leatherMat(glm::vec3(0.3f, 0.15f, 0.05f), glm::vec3(0.4f, 0.2f, 0.1f), glm::vec3(0.1f), 16.0f);

    // Round Shield 1 (Squashed solid sphere acting as a round metal shield boss)
    Transform shield1Trans(largeMuseumOrigin + glm::vec3(74.0f, 6.0f, -29.6f), glm::vec3(90.0f, 0.0f, 0.0f), glm::vec3(2.5f, 0.25f, 2.5f));
    scene.addEntity(std::make_shared<Entity>(&sphereMesh, shieldMat, shield1Trans));

    // Shield 2 (Squashed solid sphere acting as a round metal shield boss)
    Transform shield2Trans(largeMuseumOrigin + glm::vec3(66.0f, 6.0f, -29.6f), glm::vec3(90.0f, 0.0f, 0.0f), glm::vec3(2.5f, 0.25f, 2.5f));
    scene.addEntity(std::make_shared<Entity>(&sphereMesh, shieldMat, shield2Trans));

    auto addPiece = [](WeaponShowcase& showcase, const std::shared_ptr<Entity>& piece) {
        showcase.pieces.push_back({ piece, piece->transform });
    };

    // Sword 1 (Broadsword)
    glm::vec3 s1Pos = largeMuseumOrigin + glm::vec3(58.0f, 6.0f, -29.6f);
    WeaponShowcase sword1{ "Broadsword", s1Pos + glm::vec3(0.0f, -0.6f, 0.0f), {}, false, false, 0.0f,
                           glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f) };
    auto s1Blade  = std::make_shared<Entity>(&cubeMesh, swordBladeMat, Transform(s1Pos + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f), glm::vec3(0.4f, 3.0f, 0.05f)));
    auto s1Tip    = std::make_shared<Entity>(&coneMesh, swordBladeMat, Transform(s1Pos + glm::vec3(0.0f, 2.8f, 0.0f), glm::vec3(0.0f), glm::vec3(0.4f, 0.6f, 0.05f)));
    auto s1Guard  = std::make_shared<Entity>(&cubeMesh, goldMat, Transform(s1Pos + glm::vec3(0.0f, -0.6f, 0.0f), glm::vec3(0.0f), glm::vec3(0.9f, 0.2f, 0.12f)));
    auto s1Grip   = std::make_shared<Entity>(&cylinderMesh, swordHandleMat, Transform(s1Pos + glm::vec3(0.0f, -1.2f, 0.0f), glm::vec3(0.0f), glm::vec3(0.18f, 1.0f, 0.18f)));
    auto s1Pommel = std::make_shared<Entity>(&sphereMesh, goldMat, Transform(s1Pos + glm::vec3(0.0f, -1.8f, 0.0f), glm::vec3(0.0f), glm::vec3(0.35f)));
    scene.addEntity(s1Blade); scene.addEntity(s1Tip); scene.addEntity(s1Guard); scene.addEntity(s1Grip); scene.addEntity(s1Pommel);
    addPiece(sword1, s1Blade); addPiece(sword1, s1Tip); addPiece(sword1, s1Guard); addPiece(sword1, s1Grip); addPiece(sword1, s1Pommel);
    weaponShowcases.push_back(sword1);

    // Sword 2 (Longsword)
    glm::vec3 s2Pos = largeMuseumOrigin + glm::vec3(50.0f, 6.0f, -29.6f);
    WeaponShowcase sword2{ "Longsword", s2Pos + glm::vec3(0.0f, -0.6f, 0.0f), {}, false, false, 0.0f,
                           glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f) };
    auto s2Blade  = std::make_shared<Entity>(&cubeMesh, swordBladeMat, Transform(s2Pos + glm::vec3(0.0f, 1.5f, 0.0f), glm::vec3(0.0f), glm::vec3(0.25f, 4.0f, 0.05f)));
    auto s2Tip    = std::make_shared<Entity>(&coneMesh, swordBladeMat, Transform(s2Pos + glm::vec3(0.0f, 3.75f, 0.0f), glm::vec3(0.0f), glm::vec3(0.25f, 0.5f, 0.05f)));
    auto s2Guard  = std::make_shared<Entity>(&cubeMesh, goldMat, Transform(s2Pos + glm::vec3(0.0f, -0.6f, 0.0f), glm::vec3(0.0f), glm::vec3(0.9f, 0.15f, 0.12f)));
    auto s2Grip   = std::make_shared<Entity>(&cylinderMesh, swordHandleMat, Transform(s2Pos + glm::vec3(0.0f, -1.3f, 0.0f), glm::vec3(0.0f), glm::vec3(0.16f, 1.25f, 0.16f)));
    auto s2Pommel = std::make_shared<Entity>(&sphereMesh, darkWoodMat, Transform(s2Pos + glm::vec3(0.0f, -2.0f, 0.0f), glm::vec3(0.0f), glm::vec3(0.3f)));
    scene.addEntity(s2Blade); scene.addEntity(s2Tip); scene.addEntity(s2Guard); scene.addEntity(s2Grip); scene.addEntity(s2Pommel);
    addPiece(sword2, s2Blade); addPiece(sword2, s2Tip); addPiece(sword2, s2Guard); addPiece(sword2, s2Grip); addPiece(sword2, s2Pommel);
    weaponShowcases.push_back(sword2);

    // Sword 3 (King Arthur's Sword)
    glm::vec3 swordPos = largeMuseumOrigin + glm::vec3(42.0f, 6.0f, -29.6f);
    WeaponShowcase sword3{ "King Arthur Sword", swordPos + glm::vec3(0.0f, -0.5f, 0.0f), {}, false, false, 0.0f,
                           glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f) };
    auto s3Blade  = std::make_shared<Entity>(&cubeMesh, metalMat, Transform(swordPos + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f), glm::vec3(0.3f, 3.0f, 0.05f)));
    auto s3Tip    = std::make_shared<Entity>(&coneMesh, metalMat, Transform(swordPos + glm::vec3(0.0f, 2.75f, 0.0f), glm::vec3(0.0f), glm::vec3(0.3f, 0.5f, 0.05f)));
    auto s3Guard  = std::make_shared<Entity>(&cylinderMesh, goldMat, Transform(swordPos + glm::vec3(0.0f, -0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 90.0f), glm::vec3(0.15f, 1.2f, 0.15f)));
    auto s3Grip   = std::make_shared<Entity>(&cylinderMesh, leatherMat, Transform(swordPos + glm::vec3(0.0f, -1.2f, 0.0f), glm::vec3(0.0f), glm::vec3(0.1f, 1.4f, 0.1f)));
    auto s3Pommel = std::make_shared<Entity>(&sphereMesh, goldMat, Transform(swordPos + glm::vec3(0.0f, -1.9f, 0.0f), glm::vec3(0.0f), glm::vec3(0.25f, 0.25f, 0.25f)));
    scene.addEntity(s3Blade); scene.addEntity(s3Tip); scene.addEntity(s3Guard); scene.addEntity(s3Grip); scene.addEntity(s3Pommel);
    addPiece(sword3, s3Blade); addPiece(sword3, s3Tip); addPiece(sword3, s3Guard); addPiece(sword3, s3Grip); addPiece(sword3, s3Pommel);
    weaponShowcases.push_back(sword3);

    // Realistic Viking Axe (Vertical on the wall)
    glm::vec3 axePos = largeMuseumOrigin + glm::vec3(82.0f, 6.0f, -29.6f);
    WeaponShowcase axeShowcase{ "Viking Axe", axePos + glm::vec3(0.0f, 1.5f, 0.0f), {}, true, false, 0.0f,
                                glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f) };
    // Handle
    auto axeHandle = std::make_shared<Entity>(&cylinderMesh, darkWoodMat, Transform(axePos, glm::vec3(0.0f), glm::vec3(0.15f, 4.0f, 0.15f)));
    scene.addEntity(axeHandle);
    addPiece(axeShowcase, axeHandle);
    // Leather grip wrap
    auto axeGrip = std::make_shared<Entity>(&cylinderMesh, leatherMat, Transform(axePos + glm::vec3(0.0f, -1.3f, 0.0f), glm::vec3(0.0f), glm::vec3(0.16f, 1.2f, 0.16f)));
    scene.addEntity(axeGrip);
    addPiece(axeShowcase, axeGrip);
    // Axe Head Assembly (Composed for pure 3D wedge structure)
    // Eye/Socket
    auto axeSocket = std::make_shared<Entity>(&cylinderMesh, metalMat, Transform(axePos + glm::vec3(0.0f, 1.5f, 0.0f), glm::vec3(90.0f, 0.0f, 0.0f), glm::vec3(0.25f, 0.4f, 0.25f)));
    scene.addEntity(axeSocket);
    addPiece(axeShowcase, axeSocket);
    // Main neck
    auto axeNeck = std::make_shared<Entity>(&cubeMesh, metalMat, Transform(axePos + glm::vec3(-0.3f, 1.5f, 0.0f), glm::vec3(0.0f), glm::vec3(0.6f, 0.35f, 0.15f)));
    scene.addEntity(axeNeck);
    addPiece(axeShowcase, axeNeck);
    // Upper beard (cone wedge)
    auto axeUpper = std::make_shared<Entity>(&coneMesh, metalMat, Transform(axePos + glm::vec3(-0.6f, 1.75f, 0.0f), glm::vec3(0.0f, 0.0f, -20.0f), glm::vec3(0.5f, 0.7f, 0.1f)));
    scene.addEntity(axeUpper);
    addPiece(axeShowcase, axeUpper);
    // Lower beard (longer cone wedge)
    auto axeLower = std::make_shared<Entity>(&coneMesh, metalMat, Transform(axePos + glm::vec3(-0.65f, 1.1f, 0.0f), glm::vec3(0.0f, 0.0f, 200.0f), glm::vec3(0.6f, 1.2f, 0.1f)));
    scene.addEntity(axeLower);
    addPiece(axeShowcase, axeLower);
    // Edge connector smoothing the gap
    auto axeEdge = std::make_shared<Entity>(&cubeMesh, metalMat, Transform(axePos + glm::vec3(-0.75f, 1.4f, 0.0f), glm::vec3(0.0f, 0.0f, 10.0f), glm::vec3(0.2f, 1.0f, 0.05f)));
    scene.addEntity(axeEdge);
    addPiece(axeShowcase, axeEdge);

    weaponShowcases.push_back(axeShowcase);

    // === Grandfather Clock Physics-driven ===
    unsigned int texClockWood = TextureLoader::loadTexture("textures/clock_body_wood.png");
    if (texClockWood == 0) texClockWood = TextureLoader::loadTexture("textures/clock_body_wood.jpg");
    unsigned int texClockFace = TextureLoader::loadTexture("textures/clock_face.png");
    if (texClockFace == 0) texClockFace = TextureLoader::loadTexture("textures/clock_face.jpg");
    unsigned int texGold = TextureLoader::loadTexture("textures/gold.png");
    if (texGold == 0) texGold = TextureLoader::loadTexture("textures/gold.jpg");

    Material clockWoodMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.2f), 32.0f, texClockWood, true);
    Material clockFaceTexMat(glm::vec3(0.9f, 0.9f, 0.8f), glm::vec3(1.0f, 1.0f, 0.9f), glm::vec3(0.5f), 32.0f, texClockFace, true);
    Material realGoldMat(glm::vec3(0.8f, 0.6f, 0.1f), glm::vec3(1.0f, 0.8f, 0.2f), glm::vec3(1.0f), 128.0f, texGold, true);

    // Create Emissive (Unlit) counterparts for clock face and hands
    Material emClockFaceMat = clockFaceTexMat; emClockFaceMat.blendMode = 5;
    Material emGoldMat = realGoldMat; emGoldMat.blendMode = 5;
    Material emMetalMat = metalMat; emMetalMat.blendMode = 5;
    Material emDarkWoodMat = darkWoodMat; emDarkWoodMat.blendMode = 5;
    Material emLeatherMat = leatherMat; emLeatherMat.blendMode = 5;

    // Moved to the far east wall of the side wing (X = 89.2f) and lifted off the floor (Y = 5.2f)
    glm::vec3 clockPos = largeMuseumOrigin + glm::vec3(89.2f, 5.2f, 0.0f);
    
    // Rotate the clock body and face by 90 degrees to face the gallery (-X direction)
    scene.addEntity(std::make_shared<Entity>(&cubeMesh, clockWoodMat, Transform(clockPos, glm::vec3(0.0f, 90.0f, 0.0f), glm::vec3(3.0f, 8.0f, 1.5f))));
    
    Material blackMat(glm::vec3(0.0f), glm::vec3(0.0f), glm::vec3(0.0f), 1.0f);
    scene.addEntity(std::make_shared<Entity>(&cubeMesh, blackMat, Transform(clockPos + glm::vec3(-0.5f, -1.0f, 0.0f), glm::vec3(0.0f, 90.0f, 0.0f), glm::vec3(2.0f, 5.0f, 0.6f))));
    
    scene.addEntity(std::make_shared<Entity>(&cylinderMesh, emClockFaceMat, Transform(clockPos + glm::vec3(-0.76f, 2.5f, 0.0f), glm::vec3(0.0f, 0.0f, 90.0f), glm::vec3(2.5f, 0.1f, 2.5f))));

    std::vector<std::shared_ptr<Entity>> clockPendulumBits;
    std::vector<std::shared_ptr<Entity>> clockHourBits;
    std::vector<std::shared_ptr<Entity>> clockMinBits;
    std::vector<std::shared_ptr<Entity>> clockSecBits;

    auto pRod = std::make_shared<Entity>(&cylinderMesh, emGoldMat, Transform());
    auto pBob = std::make_shared<Entity>(&sphereMesh, emGoldMat, Transform());
    clockPendulumBits.push_back(pRod);
    clockPendulumBits.push_back(pBob);
    scene.addEntity(pRod); scene.addEntity(pBob);

    auto hBlade = std::make_shared<Entity>(&cubeMesh, emMetalMat, Transform());
    auto hTip = std::make_shared<Entity>(&coneMesh, emMetalMat, Transform());
    auto hGuard = std::make_shared<Entity>(&cubeMesh, emGoldMat, Transform());
    auto hGrip = std::make_shared<Entity>(&cylinderMesh, emDarkWoodMat, Transform());
    clockHourBits = {hBlade, hTip, hGuard, hGrip};
    for(auto& e : clockHourBits) scene.addEntity(e);

    auto mBlade = std::make_shared<Entity>(&cubeMesh, emMetalMat, Transform());
    auto mTip = std::make_shared<Entity>(&coneMesh, emMetalMat, Transform());
    auto mGuard = std::make_shared<Entity>(&cylinderMesh, emGoldMat, Transform());
    auto mGrip = std::make_shared<Entity>(&cylinderMesh, emLeatherMat, Transform());
    auto mPommel = std::make_shared<Entity>(&sphereMesh, emGoldMat, Transform());
    clockMinBits = {mBlade, mTip, mGuard, mGrip, mPommel};
    for(auto& e : clockMinBits) scene.addEntity(e);

    auto sRod = std::make_shared<Entity>(&cylinderMesh, emGoldMat, Transform());
    auto sTip = std::make_shared<Entity>(&coneMesh, emGoldMat, Transform());
    auto sTail = std::make_shared<Entity>(&sphereMesh, emGoldMat, Transform());
    clockSecBits = {sRod, sTip, sTail};
    for(auto& e : clockSecBits) scene.addEntity(e);
    // ========================================

    ArtworkManager::setupLargeMuseumArtworks(scene, cubeMesh, largeMuseumOrigin);

    // === Water Fountain Setup ===
    unsigned int texFountainBase = TextureLoader::loadTexture("textures/fountain_base.png");
    if (texFountainBase == 0) texFountainBase = TextureLoader::loadTexture("textures/fountain_base.jpg");
    unsigned int texFountainWater = TextureLoader::loadTexture("textures/fountain_water.png");
    if (texFountainWater == 0) texFountainWater = TextureLoader::loadTexture("textures/fountain_water.jpg");

    Material fountainMat(glm::vec3(0.6f, 0.6f, 0.7f), glm::vec3(0.8f, 0.8f, 0.9f), glm::vec3(0.5f), 32.0f, texFountainBase, texFountainBase != 0);
    
    // Bluish pond water material
    Material pondWaterMat(glm::vec3(0.1f, 0.3f, 0.5f), glm::vec3(0.2f, 0.5f, 0.8f), glm::vec3(0.8f, 0.9f, 1.0f), 128.0f, texFountainWater, texFountainWater != 0);
    pondWaterMat.blendMode = 0; // Standard lit shading
    
    // Whitish drop material
    Material dropMat(glm::vec3(0.8f, 0.9f, 1.0f), glm::vec3(0.9f, 0.95f, 1.0f), glm::vec3(1.0f), 128.0f);
    dropMat.blendMode = 0; // Emissive for whitish rendering
    
    std::vector<WaterDrop> waterDrops;
    
    auto createFountain = [&](glm::vec3 fountainPos) {
        // Basin
        Transform basinTrans(fountainPos + glm::vec3(0.0f, 0.25f, 0.0f), glm::vec3(0.0f), glm::vec3(10.0f, 0.5f, 10.0f));
        scene.addEntity(std::make_shared<Entity>(&cylinderMesh, fountainMat, basinTrans));
        
        // Inner water surface, fully filled
        Transform waterSurfTrans(fountainPos + glm::vec3(0.0f, 0.45f, 0.0f), glm::vec3(0.0f), glm::vec3(9.5f, 0.45f, 9.5f));
        scene.addEntity(std::make_shared<Entity>(&cylinderMesh, pondWaterMat, waterSurfTrans));

        // Pedestal
        Transform pedTrans(fountainPos + glm::vec3(0.0f, 1.5f, 0.0f), glm::vec3(0.0f), glm::vec3(1.5f, 3.0f, 1.5f));
        scene.addEntity(std::make_shared<Entity>(&cylinderMesh, fountainMat, pedTrans));

        int numNozzles = 12;
        int dropsPerNozzle = 15;
        glm::vec3 spawnCenter = fountainPos + glm::vec3(0.0f, 3.0f, 0.0f);

        for (int i = 0; i < numNozzles; ++i) {
            float angle = (360.0f / numNozzles) * i;
            float rad = glm::radians(angle);
            
            glm::vec3 dir(sin(rad) * 0.35f, 2.5f, cos(rad) * 0.35f);
            dir = glm::normalize(dir);

            for (int j = 0; j < dropsPerNozzle; ++j) {
                WaterDrop drop;
                Transform dropTrans(spawnCenter, glm::vec3(0.0f), glm::vec3(0.12f)); 
                drop.entity = std::make_shared<Entity>(&dropMesh, dropMat, dropTrans);
                scene.addEntity(drop.entity);
                
                float speed = 6.0f + static_cast<float>(rand() % 100) / 100.0f * 1.5f; 
                drop.baseVelocity = dir * speed;
                drop.velocity = drop.baseVelocity;
                drop.basePos = spawnCenter;
                
                float timeOffset = static_cast<float>(rand() % 200) / 100.0f; // Pre-warm physics
                drop.entity->transform.position += drop.velocity * timeOffset;
                drop.entity->transform.position.y -= 0.5f * 9.8f * timeOffset * timeOffset;
                drop.velocity.y -= 9.8f * timeOffset;
                
                waterDrops.push_back(drop);
            }
        }
    };
    
    // Place fountains in the front yard, left and right of the pathway
    createFountain(largeMuseumOrigin + glm::vec3(-35.0f, 0.0f, 130.0f)); // Left fountain
    createFountain(largeMuseumOrigin + glm::vec3(35.0f, 0.0f, 130.0f));  // Right fountain
    // ============================

    std::cout << "=== Art Museum Gallery Controls ===" << std::endl;
    std::cout << "W/A/S/D - Move camera" << std::endl;
    std::cout << "Space - Fly up" << std::endl;
    std::cout << "C - Fly down" << std::endl;
    std::cout << "R - Rotate camera horizontally" << std::endl;
    std::cout << "Mouse - Look around" << std::endl;
    std::cout << "E - Interact with objects (doors, etc.)" << std::endl;
    std::cout << "E + Y - Rotate object (custom rotation)" << std::endl;
    std::cout << "T - Default (Simple Texture without Surface Color) for chess" << std::endl;
    std::cout << "B - Blended texture multiplied by surface color for chess" << std::endl;
    std::cout << "V - Calculate color computations from the vertex level (Gouraud)" << std::endl;
    std::cout << "G - Calculate color computations from the fragment level (Phong)" << std::endl;
    std::cout << "1 - Toggle Directional Light" << std::endl;
    std::cout << "2 - Toggle Point Lights" << std::endl;
    std::cout << "3 - Toggle Spot Light" << std::endl;
    std::cout << "4 - Toggle Single/Quad Viewport Mode" << std::endl;
    std::cout << "5 - Toggle Ambient Component" << std::endl;
    std::cout << "6 - Toggle Diffuse Component" << std::endl;
    std::cout << "7 - Toggle Specular Component" << std::endl;
    std::cout << "F - Toggle Fullscreen" << std::endl;
    std::cout << "\n--- Quad View Info ---" << std::endl;
    std::cout << "All viewports follow main camera position" << std::endl;
    std::cout << "Mouse Drag - Pan viewport offset" << std::endl;
    std::cout << "Scroll Wheel - Zoom in/out" << std::endl;
    std::cout << "Arrow Keys - Pan all viewports" << std::endl;
    std::cout << "ESC - Exit" << std::endl;
    std::cout << "====================================" << std::endl;

    bool eKeyPressed = false;
    bool yKeyPressed = false;
    bool key0Pressed = false;
    bool key1Pressed = false;
    bool key2Pressed = false;
    bool key3Pressed = false;
    bool key4Pressed = false;
    bool key5Pressed = false;
    bool key6Pressed = false;
    bool key7Pressed = false;
    bool fKeyPressed = false;

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        Time::update(currentFrame);

        Input::processInput(window, Time::getDeltaTime());
        
        checkAutoDoors(camera);
        
        // Texture Blending & Shading Controls
        if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS)
        {
            for (auto& entity : scene.entities) {
                if (entity->material.diffuseMap == texPiece) entity->material.blendMode = 1;
            }
        }
        if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS)
        {
            for (auto& entity : scene.entities) {
                if (entity->material.diffuseMap == texPiece) entity->material.blendMode = 2;
            }
        }
        if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS)
        {
            for (auto& entity : scene.entities) {
                if (entity->material.diffuseMap == texPiece) entity->material.blendMode = 3;
            }
        }
        if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS)
        {
            for (auto& entity : scene.entities) {
                if (entity->material.diffuseMap == texPiece) entity->material.blendMode = 4;
            }
        }

        if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS)
        {
            if (!key0Pressed)
            {
                key0Pressed = true;
                currentShadingMode = (currentShadingMode == PHONG) ? GOURAUD : PHONG;
                std::cout << "Switched to " << (currentShadingMode == PHONG ? "Phong" : "Gouraud") << " Shading (Global)" << std::endl;
            }
        }
        else
        {
            key0Pressed = false;
        }

        // --- Grandfather Clock Physics & Animation ---
        auto now = std::chrono::system_clock::now();
        time_t tt = std::chrono::system_clock::to_time_t(now);
        
        tm local_tm;
#ifdef _WIN32
        localtime_s(&local_tm, &tt);
#else
        localtime_r(&tt, &local_tm);
#endif
        
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
        
        float second = local_tm.tm_sec + ms.count() / 1000.0f;
        float minute = local_tm.tm_min + second / 60.0f;
        float hour = local_tm.tm_hour % 12 + minute / 60.0f;

        float secAngle = second * 6.0f; 
        float minAngle = minute * 6.0f;
        float hourAngle = hour * 30.0f; 

        // 2-second swing (period = 2.0 -> omega = PI)
        float pendAngle = 12.0f * sin(currentFrame * glm::pi<float>()); 
        float pRad = glm::radians(pendAngle);
        
        // Positive rotation around X axis moves -Y towards -Z. Make pDown perfectly match this rotation.
        glm::vec3 pDown(0.0f, -cos(pRad), -sin(pRad));
        glm::vec3 pivotPend = clockPos + glm::vec3(-0.85f, 1.0f, 0.0f); 

        // Rod swings around top pivot
        clockPendulumBits[0]->transform.position = pivotPend + pDown * 1.5f;
        clockPendulumBits[0]->transform.rotation = glm::vec3(pendAngle, 0.0f, 0.0f);
        clockPendulumBits[0]->transform.scale = glm::vec3(0.06f, 3.0f, 0.06f);

        // Bob weight follows at 3m length
        clockPendulumBits[1]->transform.position = pivotPend + pDown * 3.0f;
        clockPendulumBits[1]->transform.rotation = glm::vec3(pendAngle, 0.0f, 0.0f); 
        clockPendulumBits[1]->transform.scale = glm::vec3(0.2f, 0.7f, 0.7f); 

        auto placeHandPart = [&](std::shared_ptr<Entity> ent, glm::vec3 pivot, float angleDeg, glm::vec3 localOffset, glm::vec3 scale, float xOffset = 0.0f, float addRot = 0.0f) {
            float rad = glm::radians(angleDeg); 
            // Rotating calculations for a face mounted on the X plane facing -X (Right is +Z)
            glm::vec3 upDir(0.0f, cos(rad), sin(rad));
            glm::vec3 rightDir(0.0f, -sin(rad), cos(rad)); 
            
            glm::vec3 worldPos = pivot + upDir * localOffset.y + rightDir * localOffset.x + glm::vec3(-(xOffset + localOffset.z), 0.0f, 0.0f);
            ent->transform.position = worldPos;
            // Rotation around X axis perfectly tilts Y into Z, matching the new orientation
            ent->transform.rotation = glm::vec3(angleDeg + addRot, 0.0f, 0.0f);
            ent->transform.scale = scale;
        };

        glm::vec3 clockFaceCenter = clockPos + glm::vec3(-0.86f, 2.5f, 0.0f);
        
        // Hour (Dagger)
        placeHandPart(clockHourBits[0], clockFaceCenter, hourAngle, glm::vec3(0.0f, 0.45f, 0.0f), glm::vec3(0.04f, 0.9f, 0.12f)); // Blade
        placeHandPart(clockHourBits[1], clockFaceCenter, hourAngle, glm::vec3(0.0f, 0.95f, 0.0f), glm::vec3(0.04f, 0.15f, 0.12f)); // Tip
        placeHandPart(clockHourBits[2], clockFaceCenter, hourAngle, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.06f, 0.06f, 0.35f)); // Guard
        placeHandPart(clockHourBits[3], clockFaceCenter, hourAngle, glm::vec3(0.0f, -0.15f, 0.0f), glm::vec3(0.06f, 0.3f, 0.06f)); // Grip

        // Minute (Sword)
        placeHandPart(clockMinBits[0], clockFaceCenter, minAngle, glm::vec3(0.0f, 0.7f, 0.0f), glm::vec3(0.04f, 1.4f, 0.08f), 0.02f); 
        placeHandPart(clockMinBits[1], clockFaceCenter, minAngle, glm::vec3(0.0f, 1.45f, 0.0f), glm::vec3(0.04f, 0.15f, 0.08f), 0.02f); 
        placeHandPart(clockMinBits[2], clockFaceCenter, minAngle, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.04f, 0.45f, 0.04f), 0.02f, 90.0f); // Guard 
        placeHandPart(clockMinBits[3], clockFaceCenter, minAngle, glm::vec3(0.0f, -0.2f, 0.0f), glm::vec3(0.04f, 0.4f, 0.04f), 0.02f); 
        placeHandPart(clockMinBits[4], clockFaceCenter, minAngle, glm::vec3(0.0f, -0.45f, 0.0f), glm::vec3(0.1f), 0.02f); 

        // Second (Needle)
        placeHandPart(clockSecBits[0], clockFaceCenter, secAngle, glm::vec3(0.0f, 0.6f, 0.0f), glm::vec3(0.02f, 1.6f, 0.02f), 0.05f); 
        placeHandPart(clockSecBits[1], clockFaceCenter, secAngle, glm::vec3(0.0f, 1.45f, 0.0f), glm::vec3(0.02f, 0.1f, 0.02f), 0.05f); 
        placeHandPart(clockSecBits[2], clockFaceCenter, secAngle, glm::vec3(0.0f, -0.3f, 0.0f), glm::vec3(0.08f), 0.05f); 
        // ----------------------------------------------

        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
        {
            if (!key1Pressed)
            {
                key1Pressed = true;
                lightingSystem.toggleDirectionalLight();
                std::cout << "Directional Light: " << (lightingSystem.directionalLight.enabled ? "ON" : "OFF") << std::endl;
            }
        }
        else
        {
            key1Pressed = false;
        }

        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        {
            if (!key2Pressed)
            {
                key2Pressed = true;
                lightingSystem.togglePointLights();
                std::cout << "Point Lights: " << (lightingSystem.arePointLightsEnabled() ? "ON" : "OFF") << std::endl;
            }
        }
        else
        {
            key2Pressed = false;
        }

        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
        {
            if (!key3Pressed)
            {
                key3Pressed = true;
                lightingSystem.toggleSpotLight();
                std::cout << "Spot Light: " << (!lightingSystem.spotLights.empty() && lightingSystem.spotLights[0].enabled ? "ON" : "OFF") << std::endl;
            }
        }
        else
        {
            key3Pressed = false;
        }

        if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)
        {
            if (!key4Pressed)
            {
                key4Pressed = true;
                viewportManager.toggleMode();
                
                if (viewportManager.currentMode == QUAD_VIEW)
                {
                    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                    glfwSetCursorPosCallback(window, viewport_cursor_position_callback);
                }
                else
                {
                    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                    glfwSetCursorPosCallback(window, Input::mouse_callback);
                }
                
                std::cout << "Viewport Mode: " << (viewportManager.currentMode == SINGLE_VIEW ? "Single View" : "Quad View") << std::endl;
            }
        }
        else
        {
            key4Pressed = false;
        }

        if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS)
        {
            if (!key5Pressed)
            {
                key5Pressed = true;
                lightingSystem.toggleAmbient();
                std::cout << "Ambient Component: " << (lightingSystem.ambientEnabled ? "ON" : "OFF") << std::endl;
            }
        }
        else
        {
            key5Pressed = false;
        }

        if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS)
        {
            if (!key6Pressed)
            {
                key6Pressed = true;
                lightingSystem.toggleDiffuse();
                std::cout << "Diffuse Component: " << (lightingSystem.diffuseEnabled ? "ON" : "OFF") << std::endl;
            }
        }
        else
        {
            key6Pressed = false;
        }

        if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS)
        {
            if (!key7Pressed)
            {
                key7Pressed = true;
                lightingSystem.toggleSpecular();
                std::cout << "Specular Component: " << (lightingSystem.specularEnabled ? "ON" : "OFF") << std::endl;
            }
        }
        else
        {
            key7Pressed = false;
        }

        if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
        {
            if (!fKeyPressed)
            {
                fKeyPressed = true;
                isFullScreen = !isFullScreen;
                
                GLFWmonitor* monitor = glfwGetPrimaryMonitor();
                const GLFWvidmode* mode = glfwGetVideoMode(monitor);
                
                if (isFullScreen)
                {
                    glfwGetWindowPos(window, &windowedX, &windowedY);
                    glfwGetWindowSize(window, &windowedWidth, &windowedHeight);
                    glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
                    std::cout << "Switched to Fullscreen mode" << std::endl;
                }
                else
                {
                    glfwSetWindowMonitor(window, nullptr, windowedX, windowedY, windowedWidth, windowedHeight, 0);
                    std::cout << "Switched to Windowed mode" << std::endl;
                }
            }
        }
        else
        {
            fKeyPressed = false;
        }

        if (viewportManager.currentMode == QUAD_VIEW)
        {
            if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
                viewportManager.handleKeyPress(GLFW_KEY_UP);
            if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
                viewportManager.handleKeyPress(GLFW_KEY_DOWN);
            if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
                viewportManager.handleKeyPress(GLFW_KEY_LEFT);
            if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
                viewportManager.handleKeyPress(GLFW_KEY_RIGHT);
        }

        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        {
            if (!eKeyPressed)
            {
                eKeyPressed = true;
                bool ctrlPressed = (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS || 
                                    glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS);

                // Trigger nearest weapon showcase independently
                int nearestWeapon = -1;
                float nearestDist = 1e9f;
                for (int i = 0; i < static_cast<int>(weaponShowcases.size()); ++i)
                {
                    float d = glm::length(camera.Position - weaponShowcases[i].restCenter);
                    if (d < nearestDist)
                    {
                        nearestDist = d;
                        nearestWeapon = i;
                    }
                }

                if (nearestWeapon >= 0 && nearestDist <= 22.0f)
                {
                    auto& w = weaponShowcases[nearestWeapon];
                    w.animating = true;
                    w.animTime = 0.0f;
                    w.anchorPos = camera.Position;
                    w.anchorLook = glm::normalize(-camera.Front);
                    w.anchorRight = glm::normalize(camera.Right);
                    w.anchorUp = glm::normalize(camera.Up);
                    std::cout << "Triggered " << w.name << " showcase" << std::endl;
                    continue;
                }

                Interactable* target = findInteractableInFront(camera);
                if (target)
                {
                    if (ctrlPressed && target->type == ROTATABLE_OBJECT) {
                        target->isSpinning = !target->isSpinning;
                        std::cout << "Toggled continuous spinning for: " << target->name << std::endl;
                    } else if (target->type == SAILBOAT_ANIMATION) {
                        target->isSpinning = !target->isSpinning;
                        std::cout << "Toggled Sailboat Animation" << std::endl;
                    } else {
                        target->interact();
                        std::cout << "Interacted with: " << target->name;
                        if (target->type == DOOR)
                            std::cout << " (Opened)" << (target->isOpen ? " (Opened)" : " (Closed)");
                        std::cout << std::endl;
                    }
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

        if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        {
            Interactable* target = findInteractableInFront(camera);
            if (target && target->type == ROTATABLE_OBJECT)
            {
                target->rotateObject(Time::getDeltaTime());
                std::cout << "Rotating: " << target->name << " (" << target->currentRotation << "°)" << std::endl;
            }
        }

        // Handle continuous spinning and animation
        for (auto& interactable : interactables) {
            if (interactable.type == ROTATABLE_OBJECT && interactable.isSpinning) {
                interactable.rotateObject(Time::getDeltaTime());
            }
            if (interactable.type == SAILBOAT_ANIMATION && interactable.isSpinning) {
                float time = glfwGetTime();
                // Sway the sailboat realistically
                float sway = sin(time * 1.5f) * 8.0f;
                // Pitch slightly with the wind
                float pitch = sin(time * 1.5f + 1.0f) * 2.0f;
                // Bob up and down (heaving)
                float bobY = sin(time * 2.0f) * 0.4f;
                
                for(auto& part : sailboatPartsList) {
                    part->transform.rotation.z = sway;
                    part->transform.rotation.x = pitch; 
                    part->transform.position.y = 3.5f + bobY;
                }
            } else if (interactable.type == SAILBOAT_ANIMATION && !interactable.isSpinning) {
                for(auto& part : sailboatPartsList) {
                    // Reset to resting state
                    part->transform.rotation.z = 0.0f;
                    part->transform.rotation.x = 0.0f;
                    part->transform.position.y = 3.5f;
                }
            }
        }

        // Fountain physics
        for (auto& drop : waterDrops) {
            drop.velocity.y -= 9.8f * Time::getDeltaTime();
            drop.entity->transform.position += drop.velocity * Time::getDeltaTime();
            
            if (drop.entity->transform.position.y < drop.basePos.y - 2.6f) { // Approximately slightly above the basin surface
                drop.entity->transform.position = drop.basePos;
                drop.velocity = drop.baseVelocity; 
            }
        }

        // Independent weapon showcase animations (nearest one triggers)
        for (size_t wi = 0; wi < weaponShowcases.size(); ++wi)
        {
            auto& w = weaponShowcases[wi];
            if (!w.animating)
                continue;

            w.animTime += Time::getDeltaTime();

            auto smoothStep01 = [](float x) {
                x = glm::clamp(x, 0.0f, 1.0f);
                return x * x * (3.0f - 2.0f * x);
            };

            if (!w.isAxe)
            {
                const float pullDuration = 0.30f;
                const float swingDuration = 0.75f;
                const float returnDuration = 0.45f;
                const float totalDuration = pullDuration + swingDuration + returnDuration;

                if (w.animTime >= totalDuration)
                {
                    w.animating = false;
                    for (auto& p : w.pieces)
                        p.entity->transform = p.restTransform;
                    continue;
                }

                float t = w.animTime;
                float pull = 0.0f;
                float swing = 0.0f;

                if (t < pullDuration)
                {
                    pull = smoothStep01(t / pullDuration);
                }
                else if (t < pullDuration + swingDuration)
                {
                    pull = 1.0f;
                    float u = (t - pullDuration) / swingDuration;
                    swing = sin(u * glm::two_pi<float>()) * (1.0f - 0.15f * u);
                }
                else
                {
                    float u = (t - pullDuration - swingDuration) / returnDuration;
                    pull = 1.0f - smoothStep01(u);
                    swing = sin(u * glm::pi<float>()) * 0.10f;
                }

                glm::vec3 frontCenter = w.anchorPos
                    + w.anchorLook * 2.2f
                    + w.anchorUp * (-0.30f);

                glm::vec3 baseCenter = glm::mix(w.restCenter, frontCenter, pull);
                glm::vec3 bob = w.anchorUp * (0.08f * sin((t + (float)wi) * 8.0f) * pull);

                glm::vec3 extraRot(
                    -10.0f * pull + 8.0f * swing,
                    (25.0f * pull + 35.0f * swing),
                    (6.0f * pull + 14.0f * swing)
                );

                glm::mat4 rotM(1.0f);
                rotM = glm::rotate(rotM, glm::radians(extraRot.x), glm::vec3(1.0f, 0.0f, 0.0f));
                rotM = glm::rotate(rotM, glm::radians(extraRot.y), glm::vec3(0.0f, 1.0f, 0.0f));
                rotM = glm::rotate(rotM, glm::radians(extraRot.z), glm::vec3(0.0f, 0.0f, 1.0f));

                for (auto& p : w.pieces)
                {
                    glm::vec3 local = p.restTransform.position - w.restCenter;
                    glm::vec3 rotatedLocal = glm::vec3(rotM * glm::vec4(local, 0.0f));
                    p.entity->transform.position = baseCenter + bob + rotatedLocal;
                    p.entity->transform.rotation = p.restTransform.rotation + extraRot;
                    p.entity->transform.scale = p.restTransform.scale;
                }
            }
            else
            {
                const float pullDuration = 0.18f;
                const float spinDuration = 0.65f;
                const float returnDuration = 0.25f;
                const float totalDuration = pullDuration + spinDuration + returnDuration;

                if (w.animTime >= totalDuration)
                {
                    w.animating = false;
                    for (auto& p : w.pieces)
                        p.entity->transform = p.restTransform;
                    continue;
                }

                float t = w.animTime;
                float pull = 0.0f;
                float spin01 = 0.0f;

                if (t < pullDuration)
                {
                    pull = smoothStep01(t / pullDuration);
                }
                else if (t < pullDuration + spinDuration)
                {
                    pull = 1.0f;
                    spin01 = (t - pullDuration) / spinDuration;
                }
                else
                {
                    float u = (t - pullDuration - spinDuration) / returnDuration;
                    pull = 1.0f - smoothStep01(u);
                }

                glm::vec3 frontCenter = w.anchorPos
                    + w.anchorLook * 2.0f
                    + w.anchorUp * (-0.20f);

                glm::vec3 baseCenter = glm::mix(w.restCenter, frontCenter, pull);

                float spinAngleY = 0.0f;
                float spinAngleX = -15.0f * pull;
                if (t >= pullDuration && t < pullDuration + spinDuration)
                {
                    // ~20 fast spins
                    spinAngleY = spin01 * 7200.0f;
                    spinAngleX += sin(spin01 * glm::two_pi<float>()) * 12.0f;
                }

                glm::mat4 rotM(1.0f);
                rotM = glm::rotate(rotM, glm::radians(spinAngleX), glm::vec3(1.0f, 0.0f, 0.0f));
                rotM = glm::rotate(rotM, glm::radians(spinAngleY), glm::vec3(0.0f, 1.0f, 0.0f));

                glm::vec3 extraRot(spinAngleX, spinAngleY, 0.0f);
                for (auto& p : w.pieces)
                {
                    glm::vec3 local = p.restTransform.position - w.restCenter;
                    glm::vec3 rotatedLocal = glm::vec3(rotM * glm::vec4(local, 0.0f));
                    p.entity->transform.position = baseCenter + rotatedLocal;
                    p.entity->transform.rotation = p.restTransform.rotation + extraRot;
                    p.entity->transform.scale = p.restTransform.scale;
                }
            }
        }

        if (lightingSystem.directionalLight.enabled)
        {
            // Sky blue clear color for daylight
            glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
        }
        else
        {
            // Dark clear color for night
            glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        }
        
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (currentShadingMode == PHONG)
        {
            viewportManager.renderScene(scene, phongShader);
        }
        else
        {
            viewportManager.renderScene(scene, gouraudShader);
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
    if (g_viewportManager != nullptr)
    {
        g_viewportManager->updateScreenSize(width, height);
    }
}
