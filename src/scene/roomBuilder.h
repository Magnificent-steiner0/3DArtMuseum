#ifndef ROOMBUILDER_H
#define ROOMBUILDER_H

#include <glm/glm.hpp>
#include <memory>
#include "scene.h"
#include "entity.h"
#include "transform.h"
#include "../render/mesh.h"
#include "../render/material.h"

enum WallFlags
{
    WALL_NONE = 0,
    WALL_NORTH = 1 << 0,
    WALL_SOUTH = 1 << 1,
    WALL_EAST = 1 << 2,
    WALL_WEST = 1 << 3,
    WALL_ALL = WALL_NORTH | WALL_SOUTH | WALL_EAST | WALL_WEST
};

// Ensure createRoom uses pointers to optionally skip applying ceiling/floor
void createRoom(Scene& scene, Mesh& cubeMesh, Mesh& planeMesh,
    Material& floorMat, Material& ceilingMat, Material& wallMat,
    glm::vec3 center, float width, float depth, float height,
    int wallFlags = WALL_ALL)
{
    float halfWidth = width / 2.0f;
    float halfDepth = depth / 2.0f;
    float halfHeight = height / 2.0f;

    Transform floorTrans(glm::vec3(center.x, 0.0f, center.z), glm::vec3(0.0f), glm::vec3(width, 1.0f, depth));
    auto floor = std::make_shared<Entity>(&planeMesh, floorMat, floorTrans);
    scene.addEntity(floor);

    Transform ceilingTrans(glm::vec3(center.x, height, center.z), glm::vec3(0.0f), glm::vec3(width, 1.0f, depth));
    auto ceiling = std::make_shared<Entity>(&planeMesh, ceilingMat, ceilingTrans);
    scene.addEntity(ceiling);

    if (wallFlags & WALL_NORTH)
    {
        Transform northWall(glm::vec3(center.x, halfHeight, center.z - halfDepth),
            glm::vec3(0.0f), glm::vec3(width, height, 0.2f));
        auto nWall = std::make_shared<Entity>(&cubeMesh, wallMat, northWall);
        scene.addEntity(nWall);
    }

    if (wallFlags & WALL_SOUTH)
    {
        Transform southWall(glm::vec3(center.x, halfHeight, center.z + halfDepth),
            glm::vec3(0.0f), glm::vec3(width, height, 0.2f));
        auto sWall = std::make_shared<Entity>(&cubeMesh, wallMat, southWall);
        scene.addEntity(sWall);
    }

    if (wallFlags & WALL_EAST)
    {
        Transform eastWall(glm::vec3(center.x + halfWidth, halfHeight, center.z),
            glm::vec3(0.0f), glm::vec3(0.2f, height, depth));
        auto eWall = std::make_shared<Entity>(&cubeMesh, wallMat, eastWall);
        scene.addEntity(eWall);
    }

    if (wallFlags & WALL_WEST)
    {
        Transform westWall(glm::vec3(center.x - halfWidth, halfHeight, center.z),
            glm::vec3(0.0f), glm::vec3(0.2f, height, depth));
        auto wWall = std::make_shared<Entity>(&cubeMesh, wallMat, westWall);
        scene.addEntity(wWall);
    }
}

void createWallSegment(Scene& scene, Mesh& cubeMesh, Material& wallMat,
    glm::vec3 position, glm::vec3 scale)
{
    Transform wallTrans(position, glm::vec3(0.0f), scale);
    auto wall = std::make_shared<Entity>(&cubeMesh, wallMat, wallTrans);
    scene.addEntity(wall);
}

void createDoorway(Scene& scene, Mesh& cubeMesh, Material& wallMat,
    glm::vec3 wallCenter, float wallWidth, float wallHeight, float wallThickness,
    float doorWidth, float doorHeight, bool isHorizontal)
{
    float halfWallWidth = wallWidth / 2.0f;
    float halfWallHeight = wallHeight / 2.0f;
    float halfDoorWidth = doorWidth / 2.0f;
    float halfDoorHeight = doorHeight / 2.0f;

    if (isHorizontal)
    {
        float leftSegmentWidth = (wallWidth - doorWidth) / 2.0f;
        float rightSegmentWidth = leftSegmentWidth;

        if (leftSegmentWidth > 0.1f)
        {
            glm::vec3 leftPos(wallCenter.x - halfWallWidth + leftSegmentWidth / 2.0f, wallCenter.y, wallCenter.z);
            createWallSegment(scene, cubeMesh, wallMat, leftPos,
                glm::vec3(leftSegmentWidth, wallHeight, wallThickness));
        }

        if (rightSegmentWidth > 0.1f)
        {
            glm::vec3 rightPos(wallCenter.x + halfWallWidth - rightSegmentWidth / 2.0f, wallCenter.y, wallCenter.z);
            createWallSegment(scene, cubeMesh, wallMat, rightPos,
                glm::vec3(rightSegmentWidth, wallHeight, wallThickness));
        }

        float topSegmentHeight = wallHeight - doorHeight;
        if (topSegmentHeight > 0.1f)
        {
            glm::vec3 topPos(wallCenter.x, halfWallHeight + doorHeight / 2.0f, wallCenter.z);
            createWallSegment(scene, cubeMesh, wallMat, topPos,
                glm::vec3(doorWidth, topSegmentHeight, wallThickness));
        }
    }
    else
    {
        float frontSegmentDepth = (wallWidth - doorWidth) / 2.0f;
        float backSegmentDepth = frontSegmentDepth;

        if (frontSegmentDepth > 0.1f)
        {
            glm::vec3 frontPos(wallCenter.x, wallCenter.y, wallCenter.z - halfWallWidth + frontSegmentDepth / 2.0f);
            createWallSegment(scene, cubeMesh, wallMat, frontPos,
                glm::vec3(wallThickness, wallHeight, frontSegmentDepth));
        }

        if (backSegmentDepth > 0.1f)
        {
            glm::vec3 backPos(wallCenter.x, wallCenter.y, wallCenter.z + halfWallWidth - backSegmentDepth / 2.0f);
            createWallSegment(scene, cubeMesh, wallMat, backPos,
                glm::vec3(wallThickness, wallHeight, backSegmentDepth));
        }

        float topSegmentHeight = wallHeight - doorHeight;
        if (topSegmentHeight > 0.1f)
        {
            glm::vec3 topPos(wallCenter.x, halfWallHeight + doorHeight / 2.0f, wallCenter.z);
            createWallSegment(scene, cubeMesh, wallMat, topPos,
                glm::vec3(wallThickness, topSegmentHeight, doorWidth));
        }
    }
}

void createCorridor(Scene& scene, Mesh& cubeMesh, Mesh& planeMesh,
    Material& floorMat, Material& ceilingMat, Material& wallMat,
    glm::vec3 start, glm::vec3 end, float width, float height)
{
    glm::vec3 direction = end - start;
    float length = glm::length(direction);
    direction = glm::normalize(direction);

    glm::vec3 center = (start + end) / 2.0f;

    float angle = atan2(direction.x, direction.z) * 180.0f / 3.14159265359f;

    float halfWidth = width / 2.0f;
    float halfHeight = height / 2.0f;

    Transform floorTrans(glm::vec3(center.x, 0.0f, center.z),
        glm::vec3(0.0f, angle, 0.0f),
        glm::vec3(width, 1.0f, length));
    auto floor = std::make_shared<Entity>(&planeMesh, floorMat, floorTrans);
    scene.addEntity(floor);

    Transform ceilingTrans(glm::vec3(center.x, height, center.z),
        glm::vec3(0.0f, angle, 0.0f),
        glm::vec3(width, 1.0f, length));
    auto ceiling = std::make_shared<Entity>(&planeMesh, ceilingMat, ceilingTrans);
    scene.addEntity(ceiling);

    glm::vec3 perpendicular(-direction.z, 0.0f, direction.x);

    glm::vec3 leftWallCenter = center - perpendicular * halfWidth;
    Transform leftWallTrans(glm::vec3(leftWallCenter.x, halfHeight, leftWallCenter.z),
        glm::vec3(0.0f, angle, 0.0f),
        glm::vec3(0.2f, height, length));
    auto leftWall = std::make_shared<Entity>(&cubeMesh, wallMat, leftWallTrans);
    scene.addEntity(leftWall);

    glm::vec3 rightWallCenter = center + perpendicular * halfWidth;
    Transform rightWallTrans(glm::vec3(rightWallCenter.x, halfHeight, rightWallCenter.z),
        glm::vec3(0.0f, angle, 0.0f),
        glm::vec3(0.2f, height, length));
    auto rightWall = std::make_shared<Entity>(&cubeMesh, wallMat, rightWallTrans);
    scene.addEntity(rightWall);
}

std::shared_ptr<Entity> createDoor(Scene& scene, Mesh& cubeMesh, Material& doorMat,
    glm::vec3 position, float width, float height, float thickness, bool isVertical)
{
    Transform doorTrans(position, glm::vec3(0.0f), 
        isVertical ? glm::vec3(thickness, height, width) : glm::vec3(width, height, thickness));
    auto door = std::make_shared<Entity>(&cubeMesh, doorMat, doorTrans);
    scene.addEntity(door);
    return door;
}

void createFractalTreeEntity(Scene& scene, Mesh& treeMesh, Mesh& leavesMesh, Material& treeMat, Material& leafMat, glm::vec3 position, float scale)
{
    Transform treeTrans(position, glm::vec3(0.0f), glm::vec3(scale));
    scene.addEntity(std::make_shared<Entity>(&treeMesh, treeMat, treeTrans));
    scene.addEntity(std::make_shared<Entity>(&leavesMesh, leafMat, treeTrans));
}

void createSculptureHand(Scene& scene, Mesh& handMesh, glm::vec3 position, float scale)
{
    Material stoneMat(glm::vec3(0.4f), glm::vec3(0.5f), glm::vec3(0.2f), 32.0f);

    // The entire piece is made significantly smaller and rotated to lay flat so palm is above.
    Transform handTrans(position + glm::vec3(0.0f, 1.3f, 3.0f), glm::vec3(180.0f, 0.0f, 0.0f), glm::vec3(scale * 0.020f));
    scene.addEntity(std::make_shared<Entity>(&handMesh, stoneMat, handTrans));
}

void createDoubleWall(Scene& scene, Mesh& cubeMesh, Material& inMat, Material& outMat, glm::vec3 inPos, glm::vec3 outPos, glm::vec3 scale)
{
    createWallSegment(scene, cubeMesh, inMat, inPos, scale);
    createWallSegment(scene, cubeMesh, outMat, outPos, scale);
}

void createDoubleDoorway(Scene& scene, Mesh& cubeMesh, Material& inMat, Material& outMat,
    glm::vec3 wallCenter, float wallWidth, float wallHeight, 
    float doorWidth, float doorHeight, bool isHorizontal, float inOffset, float outOffset)
{
    glm::vec3 centerIn = wallCenter + (isHorizontal ? glm::vec3(0,0,inOffset) : glm::vec3(inOffset,0,0));
    glm::vec3 centerOut = wallCenter + (isHorizontal ? glm::vec3(0,0,outOffset) : glm::vec3(outOffset,0,0));
    
    createDoorway(scene, cubeMesh, inMat, centerIn, wallWidth, wallHeight, 0.1f, doorWidth, doorHeight, isHorizontal);
    createDoorway(scene, cubeMesh, outMat, centerOut, wallWidth, wallHeight, 0.1f, doorWidth, doorHeight, isHorizontal);
}

void createLargeMuseum(Scene& scene, Mesh& cubeMesh, Mesh& planeMesh, Mesh& cylinderMesh, Mesh& coneMesh, Mesh& sphereMesh,
Mesh& treeMesh, Mesh& leavesMesh, Material& treeMat, Material& leafMat, Mesh& groundMesh,
glm::vec3 origin, 
unsigned int floorTex, unsigned int wallTexIn, unsigned int wallTexOut, unsigned int ceilingColor, 
unsigned int doorLeftTex, unsigned int doorRightTex, unsigned int streetTex, unsigned int grassTex)
{
    Material largeFloorMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.2f), 64.0f, floorTex, true);
    Material inWallMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.1f), 16.0f, wallTexIn, true);
    Material outWallMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.1f), 16.0f, wallTexOut, true);
    Material largeCeilingMat(glm::vec3(0.9f), glm::vec3(0.9f), glm::vec3(0.1f), 16.0f, 0, false);
    Material streetMat(glm::vec3(0.5f), glm::vec3(0.8f), glm::vec3(0.1f), 8.0f, streetTex, true);
    Material groundMat(glm::vec3(0.5f), glm::vec3(0.8f), glm::vec3(0.1f), 8.0f, grassTex, true);
    Material pillarMat(glm::vec3(0.8f), glm::vec3(1.0f), glm::vec3(0.5f), 64.0f, wallTexOut, true);

    Transform groundTrans(glm::vec3(0.0f, -0.05f, 0.0f), glm::vec3(0.0f), glm::vec3(2000.0f, 1.0f, 2000.0f));
    scene.addEntity(std::make_shared<Entity>(&groundMesh, groundMat, groundTrans));

    float height = 15.0f, halfH = height / 2.0f, t = 0.1f;

    Transform f1Trans(origin + glm::vec3(0.0f, 0.0f, 30.0f), glm::vec3(0.0f), glm::vec3(60.0f, 1.0f, 120.0f));
    scene.addEntity(std::make_shared<Entity>(&planeMesh, largeFloorMat, f1Trans));
    Transform c1Trans(origin + glm::vec3(0.0f, height, 30.0f), glm::vec3(0.0f), glm::vec3(60.0f, 1.0f, 120.0f));
    scene.addEntity(std::make_shared<Entity>(&planeMesh, largeCeilingMat, c1Trans));

    Transform f2Trans(origin + glm::vec3(60.0f, 0.0f, 0.0f), glm::vec3(0.0f), glm::vec3(60.0f, 1.0f, 60.0f));
    scene.addEntity(std::make_shared<Entity>(&planeMesh, largeFloorMat, f2Trans));
    Transform c2Trans(origin + glm::vec3(60.0f, height, 0.0f), glm::vec3(0.0f), glm::vec3(60.0f, 1.0f, 60.0f));
    scene.addEntity(std::make_shared<Entity>(&planeMesh, largeCeilingMat, c2Trans));

    // North Wall (Back side covers both legs): center(30, 7.5, -30)
    createDoubleWall(scene, cubeMesh, inWallMat, outWallMat, 
        origin + glm::vec3(30.0f, halfH, -29.9f), origin + glm::vec3(30.0f, halfH, -30.1f), glm::vec3(120.0f, height, t));
    
    // West Wall (Left side of Main Hall): center(-30, 7.5, 30)
    createDoubleWall(scene, cubeMesh, inWallMat, outWallMat, 
        origin + glm::vec3(-29.9f, halfH, 30.0f), origin + glm::vec3(-30.1f, halfH, 30.0f), glm::vec3(t, height, 120.0f));
        
    // East Wall 1 (Outer right side of Wing): center(90, 7.5, 0)
    createDoubleWall(scene, cubeMesh, inWallMat, outWallMat, 
        origin + glm::vec3(89.9f, halfH, 0.0f), origin + glm::vec3(90.1f, halfH, 0.0f), glm::vec3(t, height, 60.0f));
        
    // South Wall 1 (Front side of Wing): center(60, 7.5, 30)
    createDoubleWall(scene, cubeMesh, inWallMat, outWallMat, 
        origin + glm::vec3(60.0f, halfH, 29.9f), origin + glm::vec3(60.0f, halfH, 30.1f), glm::vec3(60.0f, height, t));
        
    // East Wall 2 (Inner right side of Main Hall): center(30, 7.5, 60)
    createDoubleWall(scene, cubeMesh, inWallMat, outWallMat, 
        origin + glm::vec3(29.9f, halfH, 60.0f), origin + glm::vec3(30.1f, halfH, 60.0f), glm::vec3(t, height, 60.0f));

    // South Wall 2 (Front entrance of Main Hall): center(0, 7.5, 90)
    glm::vec3 entranceCenter = origin + glm::vec3(0.0f, halfH, 90.0f);
    createDoubleDoorway(scene, cubeMesh, inWallMat, outWallMat, entranceCenter, 60.0f, height, 8.0f, 8.0f, true, -0.1f, 0.1f);

    // Path leading out
    Transform pathTrans(origin + glm::vec3(0.0f, 0.01f, 130.0f), glm::vec3(0.0f), glm::vec3(12.0f, 1.0f, 80.0f));
    scene.addEntity(std::make_shared<Entity>(&planeMesh, streetMat, pathTrans));

    // Path decorations (Benches)
    Material benchMat(glm::vec3(0.3f, 0.2f, 0.1f), glm::vec3(0.4f, 0.25f, 0.15f), glm::vec3(0.1f), 8.0f);
    for (int i = 0; i < 3; i++) {
        float zPos = origin.z + 110.0f + i * 20.0f;
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, benchMat, Transform(glm::vec3(origin.x - 7.0f, 0.3f, zPos), glm::vec3(0, 90, 0), glm::vec3(3.0f, 0.6f, 1.0f))));
        scene.addEntity(std::make_shared<Entity>(&cubeMesh, benchMat, Transform(glm::vec3(origin.x + 7.0f, 0.3f, zPos), glm::vec3(0, -90, 0), glm::vec3(3.0f, 0.6f, 1.0f))));
    }

    Transform crossTrans(origin + glm::vec3(0.0f, 0.012f, 170.0f), glm::vec3(0.0f), glm::vec3(180.0f, 1.0f, 16.0f));
    scene.addEntity(std::make_shared<Entity>(&planeMesh, streetMat, crossTrans));

    for (int i = 0; i < 4; i++) {
        createFractalTreeEntity(scene, treeMesh, leavesMesh, treeMat, leafMat, origin + glm::vec3(-15.0f, 0.0f, 105.0f + i * 18.0f), 0.7f);
        createFractalTreeEntity(scene, treeMesh, leavesMesh, treeMat, leafMat, origin + glm::vec3(15.0f, 0.0f, 105.0f + i * 18.0f), 0.7f);
        createFractalTreeEntity(scene, treeMesh, leavesMesh, treeMat, leafMat, origin + glm::vec3(-35.0f - i * 18.0f, 0.0f, 155.0f), 0.8f);
        createFractalTreeEntity(scene, treeMesh, leavesMesh, treeMat, leafMat, origin + glm::vec3(35.0f + i * 18.0f, 0.0f, 155.0f), 0.8f);
    }

    Transform pil1(origin + glm::vec3(-10.0f, halfH, 90.5f), glm::vec3(0.0f), glm::vec3(3.0f, height, 3.0f));
    auto pillar1 = std::make_shared<Entity>(&cylinderMesh, pillarMat, pil1);
    scene.addEntity(pillar1);

    Transform pil2(origin + glm::vec3(10.0f, halfH, 90.5f), glm::vec3(0.0f), glm::vec3(3.0f, height, 3.0f));
    auto pillar2 = std::make_shared<Entity>(&cylinderMesh, pillarMat, pil2);
    scene.addEntity(pillar2);
    
    Material titleMat(glm::vec3(0.0f), glm::vec3(0.0f), glm::vec3(0.0f), 32.0f); // Placeholder
    Transform titleTrans(origin + glm::vec3(0.0f, height - 2.0f, 90.0f + 0.3f), glm::vec3(0.0f), glm::vec3(20.0f, 3.0f, 0.2f));
    auto titleBox = std::make_shared<Entity>(&cubeMesh, titleMat, titleTrans);
    scene.addEntity(titleBox);

    // Placeholder sculpture base inside the First Section
    Material pedestalMat(glm::vec3(0.3f), glm::vec3(0.4f), glm::vec3(0.2f), 64.0f);
    Transform pedestalTrans(origin + glm::vec3(0.0f, 1.5f, 30.0f), glm::vec3(0.0f), glm::vec3(6.0f, 3.0f, 4.0f));
    scene.addEntity(std::make_shared<Entity>(&cubeMesh, pedestalMat, pedestalTrans));

    // The Pointing Hand setup directly on top of the box
    // createSculptureHand(scene, handMesh, origin + glm::vec3(0.0f, 3.0f, 30.0f), 1.6f);
}

#endif
