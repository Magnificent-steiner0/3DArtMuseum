#ifndef ARTWORKMANAGER_H
#define ARTWORKMANAGER_H

#include <glm/glm.hpp>
#include <memory>
#include <vector>
#include <string>
#include "scene.h"
#include "entity.h"
#include "transform.h"
#include "../render/mesh.h"
#include "../render/material.h"
#include "../render/textureLoader.h"

class ArtworkManager
{
public:
    static void createFramedArtwork(Scene& scene, Mesh& cubeMesh, 
                                     Material& frameMat, Material& artMat,
                                     glm::vec3 position, glm::vec3 rotation, 
                                     glm::vec3 artworkSize)
    {
        Transform frameTransform(position, rotation, 
            glm::vec3(artworkSize.x + 0.2f, artworkSize.y + 0.2f, 0.15f));
        auto frame = std::make_shared<Entity>(&cubeMesh, frameMat, frameTransform);
        scene.addEntity(frame);

        glm::vec3 artOffset(0.0f, 0.0f, 0.08f);
        if (rotation.y == 90.0f) {
            artOffset = glm::vec3(0.08f, 0.0f, 0.0f);
        } else if (rotation.y == -90.0f) {
            artOffset = glm::vec3(-0.08f, 0.0f, 0.0f);
        } else if (rotation.y == 180.0f) {
            artOffset = glm::vec3(0.0f, 0.0f, -0.08f);
        }
        
        Transform artworkTransform(position + artOffset, rotation, 
            glm::vec3(artworkSize.x, artworkSize.y, 0.02f));
        auto artwork = std::make_shared<Entity>(&cubeMesh, artMat, artworkTransform);
        scene.addEntity(artwork);
    }

    static Material createFrameMaterial()
    {
        return Material(
            glm::vec3(0.15f, 0.12f, 0.05f),
            glm::vec3(0.3f, 0.25f, 0.1f),
            glm::vec3(0.6f, 0.5f, 0.3f),
            64.0f
        );
    }

    static std::vector<Material> createArtworkMaterials()
    {
        std::vector<Material> materials;
        std::vector<std::string> texturePaths = {
            "artworks/02_the-consequences-of-war-1638.jpg",
            "artworks/03_the-birth-of-venus-1485.jpg",
            "artworks/04_the-starry-night-1889.jpg",
            "artworks/05_the-potato-eaters-1885.jpg",
            "artworks/06_entf-hrung-des-prometheus.jpg",
            "artworks/07_the-speed-of-an-autumobile-1913.jpg",
            "artworks/08_aroundfish-1926.jpg",
            "artworks/09_santal-couples-1968.Jpeg",
            "artworks/10_yang-guifei-mounting-a-horse-1300.jpg",
            "artworks/01_Joynal_Abedin.Jpeg"
        };
        
        for (int i = 0; i < 10; ++i) {
            unsigned int texID = TextureLoader::loadTexture(texturePaths[i].c_str());
            materials.push_back(Material(
                glm::vec3(0.8f),      // ambient
                glm::vec3(1.0f),      // diffuse
                glm::vec3(0.2f),      // specular
                32.0f,                // shininess
                texID,                // diffuseMap
                true                  // hasTexture
            ));
        }

        return materials;
    }

    static Material createLargeArtworkMaterial()
    {
        unsigned int texID = TextureLoader::loadTexture("artworks/11_the-belvedere-from-gesehen-vienna-1759.jpg");
        return Material(
            glm::vec3(0.8f),
            glm::vec3(1.0f),
            glm::vec3(0.2f),
            32.0f,
            texID,
            true
        );
    }

    static void setupLargeMuseumArtworks(Scene& scene, Mesh& cubeMesh, glm::vec3 origin)
    {
        Material frameMat = createFrameMaterial();
        std::vector<Material> artMats = createArtworkMaterials();
        Material extraLargeMat = createLargeArtworkMaterial();

        float yHeight = 6.0f; // much higher ceiling in large museum

        // 1. Extra Large Landscape on the flat Back Wall (North wall)
        // Back wall spans x: -30 to +30, we place it at z = -29.8 facing South
        createFramedArtwork(
            scene, cubeMesh, frameMat, extraLargeMat,
            origin + glm::vec3(0.0f, 8.0f, -29.8f),
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(20.0f, 8.0f, 0.05f) // Extra Large
        );

        // 2. Portraits & Landscapes along Left Wall (West Wall)
        // Left wall spans z: -30 to 90. Place at x = -29.8 facing East (rot 90)
        for (int i = 0; i < 5; i++)
        {
            float zPos = -10.0f + i * 18.0f;
            bool isPortrait = (i % 2 == 0);
            glm::vec3 sz = isPortrait ? glm::vec3(4.0f, 6.0f, 0.05f) : glm::vec3(8.0f, 5.0f, 0.05f); // Alternate large sizes
            
            createFramedArtwork(
                scene, cubeMesh, frameMat, artMats[i],
                origin + glm::vec3(-29.8f, yHeight, zPos),
                glm::vec3(0.0f, 90.0f, 0.0f),
                sz
            );
        }

        // 3. A mix on the Right Wall (East Wall 2) 
        // Note: Right wall of Main Hall only solid from z: +30 to +90. Place at x = 29.8 facing West (rot -90)
        for (int i = 0; i < 3; i++)
        {
            float zPos = 40.0f + i * 15.0f;
            glm::vec3 sz = glm::vec3(5.0f, 5.0f, 0.05f); // Medium squares
            
            createFramedArtwork(
                scene, cubeMesh, frameMat, artMats[i+5],
                origin + glm::vec3(29.8f, yHeight, zPos),
                glm::vec3(0.0f, -90.0f, 0.0f),
                sz
            );
        }
    }

    static void setupGalleryArtworks(Scene& scene, Mesh& cubeMesh)
    {
        Material frameMaterial = createFrameMaterial();
        std::vector<Material> artworkMaterials = createArtworkMaterials();
        Material largeArtworkMaterial = createLargeArtworkMaterial();

        float artworkWidth = 2.5f;
        float artworkHeight = 2.0f;
        float artworkY = 3.0f;
        float spacing = 7.0f;

        float northWallZ = -14.9f;
        float southWallZ = 14.9f;
        float westWallX = -19.9f;

        for (int i = 0; i < 5; i++)
        {
            float xPos = -14.0f + i * spacing;
            
            // North Wall
            createFramedArtwork(
                scene, cubeMesh, frameMaterial, artworkMaterials[i],
                glm::vec3(xPos, artworkY, northWallZ),
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(artworkWidth, artworkHeight, 0.02f)
            );

            // South Wall (use next 5 textures)
            createFramedArtwork(
                scene, cubeMesh, frameMaterial, artworkMaterials[i + 5],
                glm::vec3(xPos, artworkY, southWallZ),
                glm::vec3(0.0f, 180.0f, 0.0f),
                glm::vec3(artworkWidth, artworkHeight, 0.02f)
            );
        }

        float largeArtworkWidth = 12.0f;
        float largeArtworkHeight = 4.0f;
        createFramedArtwork(
            scene, cubeMesh, frameMaterial, largeArtworkMaterial,
            glm::vec3(westWallX, artworkY, 0.0f),
            glm::vec3(0.0f, 90.0f, 0.0f),
            glm::vec3(largeArtworkWidth, largeArtworkHeight, 0.02f)
        );
    }
};

#endif
