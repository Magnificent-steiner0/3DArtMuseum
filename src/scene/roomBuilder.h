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

#endif
