#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <vector>
#include <glm/glm.hpp>
#include <cmath>
#include <functional>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#define PI 3.14159265359f

class Geometry
{
public:
    static std::vector<float> createCube()
    {
        std::vector<float> vertices = {
            // Front face
            -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 1.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 1.0f, 1.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 1.0f, 1.0f,
            -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.0f, 1.0f,
            -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.0f, 0.0f,

            // Back face
            -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 0.0f,
            -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 1.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 1.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 1.0f,
             0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 0.0f,
            -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 0.0f,

            // Left face
            -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 1.0f,
            -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
            -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 0.0f,
            -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 0.0f,
            -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 0.0f,
            -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 1.0f,

            // Right face
             0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
             0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 0.0f,
             0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 0.0f,
             0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 1.0f,
             0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 1.0f,

            // Bottom face
            -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 0.0f, 0.0f,
             0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 1.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 1.0f, 1.0f,
             0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 1.0f, 1.0f,
            -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 0.0f, 1.0f,
            -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 0.0f, 0.0f,

            // Top face
            -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 0.0f, 1.0f,
            -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 0.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 1.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 1.0f, 1.0f,
            -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 0.0f, 1.0f
        };
        return vertices;
    }

    static std::vector<float> createPlane(float uScale = 1.0f, float vScale = 1.0f)
    {
        std::vector<float> vertices = {
            -0.5f, 0.0f,  0.5f,  0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
             0.5f, 0.0f,  0.5f,  0.0f, 1.0f, 0.0f, uScale, 0.0f,
             0.5f, 0.0f, -0.5f,  0.0f, 1.0f, 0.0f, uScale, vScale,
             0.5f, 0.0f, -0.5f,  0.0f, 1.0f, 0.0f, uScale, vScale,
            -0.5f, 0.0f, -0.5f,  0.0f, 1.0f, 0.0f, 0.0f, vScale,
            -0.5f, 0.0f,  0.5f,  0.0f, 1.0f, 0.0f, 0.0f, 0.0f
        };
        return vertices;
    }

    static void createCylinder(std::vector<float>& vertices, std::vector<unsigned int>& indices,
                               float radius = 0.5f, float height = 1.0f, int sectorCount = 36)
    {
        vertices.clear();
        indices.clear();

        float halfHeight = height / 2.0f;
        float sectorStep = 2 * PI / sectorCount;

        // Vertices
        for (int i = 0; i <= 1; ++i)
        {
            float y = -halfHeight + i * height;
            float v = 1.0f - i;

            for (int j = 0; j <= sectorCount; ++j)
            {
                float sectorAngle = j * sectorStep;
                float x = radius * cosf(sectorAngle);
                float z = radius * sinf(sectorAngle);

                vertices.push_back(x);
                vertices.push_back(y);
                vertices.push_back(z);

                vertices.push_back(x / radius);
                vertices.push_back(0.0f);
                vertices.push_back(z / radius);

                float u = (float)j / sectorCount;
                vertices.push_back(u);
                vertices.push_back(v);
            }
        }

        // Indices
        for (int j = 0; j < sectorCount; ++j)
        {
            int k1 = j;
            int k2 = j + sectorCount + 1;

            indices.push_back(k1);
            indices.push_back(k1 + 1);
            indices.push_back(k2);

            indices.push_back(k2);
            indices.push_back(k1 + 1);
            indices.push_back(k2 + 1);
        }

        // Bottom Cap
        int baseIndex = vertices.size() / 8;
        vertices.push_back(0.0f); vertices.push_back(-halfHeight); vertices.push_back(0.0f);
        vertices.push_back(0.0f); vertices.push_back(-1.0f); vertices.push_back(0.0f);
        vertices.push_back(0.5f); vertices.push_back(0.5f);

        for (int j = 0; j <= sectorCount; ++j) {
            float sectorAngle = j * sectorStep;
            float x = radius * cosf(sectorAngle);
            float z = radius * sinf(sectorAngle);
            vertices.push_back(x); vertices.push_back(-halfHeight); vertices.push_back(z);
            vertices.push_back(0.0f); vertices.push_back(-1.0f); vertices.push_back(0.0f);
            vertices.push_back(x/radius*0.5f + 0.5f); vertices.push_back(z/radius*0.5f + 0.5f);
        }
        for (int j = 0; j < sectorCount; ++j) {
            indices.push_back(baseIndex);
            indices.push_back(baseIndex + j + 2);
            indices.push_back(baseIndex + j + 1);
        }

        // Top Cap
        baseIndex = vertices.size() / 8;
        vertices.push_back(0.0f); vertices.push_back(halfHeight); vertices.push_back(0.0f);
        vertices.push_back(0.0f); vertices.push_back(1.0f); vertices.push_back(0.0f);
        vertices.push_back(0.5f); vertices.push_back(0.5f);

        for (int j = 0; j <= sectorCount; ++j) {
            float sectorAngle = j * sectorStep;
            float x = radius * cosf(sectorAngle);
            float z = radius * sinf(sectorAngle);
            vertices.push_back(x); vertices.push_back(halfHeight); vertices.push_back(z);
            vertices.push_back(0.0f); vertices.push_back(1.0f); vertices.push_back(0.0f);
            vertices.push_back(x/radius*0.5f + 0.5f); vertices.push_back(z/radius*0.5f + 0.5f);
        }
        for (int j = 0; j < sectorCount; ++j) {
            indices.push_back(baseIndex);
            indices.push_back(baseIndex + j + 1);
            indices.push_back(baseIndex + j + 2);
        }
    }

    static void createCone(std::vector<float>& vertices, std::vector<unsigned int>& indices,
                           float radius = 0.5f, float height = 1.0f, int sectorCount = 36)
    {
        vertices.clear();
        indices.clear();

        float halfHeight = height / 2.0f;
        float sectorStep = 2 * PI / sectorCount;

        // Base center vertex
        vertices.push_back(0.0f); vertices.push_back(-halfHeight); vertices.push_back(0.0f);
        vertices.push_back(0.0f); vertices.push_back(-1.0f); vertices.push_back(0.0f);
        vertices.push_back(0.5f); vertices.push_back(0.5f);

        // Top peak vertex
        vertices.push_back(0.0f); vertices.push_back(halfHeight); vertices.push_back(0.0f);
        vertices.push_back(0.0f); vertices.push_back(1.0f); vertices.push_back(0.0f);
        vertices.push_back(0.5f); vertices.push_back(1.0f); // Top center UV

        int baseCenterIdx = 0;
        int topIdx = 1;

        // Base circle
        for (int j = 0; j <= sectorCount; ++j)
        {
            float sectorAngle = j * sectorStep;
            float x = radius * cosf(sectorAngle);
            float z = radius * sinf(sectorAngle);
            
            // Base vertex (normal pointing down/outwardly)
            // Normal calculation for a cone face:
            // Tangent along base is (-sin, 0, cos). Vector to top is (-x, height, -z).
            // Cross product => normal = (height*cos, radius, height*sin)
            glm::vec3 normal = glm::normalize(glm::vec3(height * cosf(sectorAngle), radius, height * sinf(sectorAngle)));

            vertices.push_back(x);
            vertices.push_back(-halfHeight);
            vertices.push_back(z);
            vertices.push_back(normal.x);
            vertices.push_back(normal.y);
            vertices.push_back(normal.z);
            
            float u = (float)j / sectorCount;
            vertices.push_back(u);
            vertices.push_back(0.0f);
        }

        int circleStartIdx = 2;

        for (int j = 0; j < sectorCount; ++j)
        {
            // Base face
            indices.push_back(circleStartIdx + j + 1);
            indices.push_back(circleStartIdx + j);
            indices.push_back(baseCenterIdx);

            // Side face
            indices.push_back(circleStartIdx + j);
            indices.push_back(circleStartIdx + j + 1);
            indices.push_back(topIdx);
        }
    }

    static void createGrass(std::vector<float>& vertices, std::vector<unsigned int>& indices, float extent = 100.0f, int count = 5000, std::function<bool(float, float)> exclude = nullptr)
    {
        vertices.clear();
        indices.clear();
        unsigned int index = 0;
        
        srand(12345);
        for(int i = 0; i < count; ) 
        {
            float x = ((rand() % 2000) / 1000.0f - 1.0f) * (extent / 2.0f);
            float z = ((rand() % 2000) / 1000.0f - 1.0f) * (extent / 2.0f);
            
            if (exclude != nullptr && exclude(x, z))
            {
                continue;
            }
            
            float width = 0.1f + ((rand() % 100) / 2000.0f);
            float height = 0.3f + ((rand() % 100) / 500.0f);
            float y = 0.0f; 

            // V1: bottom left
            vertices.push_back(x - width/2); vertices.push_back(y); vertices.push_back(z);
            vertices.push_back(0.0f); vertices.push_back(1.0f); vertices.push_back(0.0f);
            vertices.push_back(0.0f); vertices.push_back(0.0f);

            // V2: bottom right
            vertices.push_back(x + width/2); vertices.push_back(y); vertices.push_back(z);
            vertices.push_back(0.0f); vertices.push_back(1.0f); vertices.push_back(0.0f);
            vertices.push_back(1.0f); vertices.push_back(0.0f);

            // V3: top center
            float topZoffset = ((rand() % 100) / 1000.0f);
            vertices.push_back(x); vertices.push_back(y + height); vertices.push_back(z + topZoffset);
            vertices.push_back(0.0f); vertices.push_back(1.0f); vertices.push_back(0.0f);
            vertices.push_back(0.5f); vertices.push_back(1.0f);

            indices.push_back(index);
            indices.push_back(index+1);
            indices.push_back(index+2);
            index += 3;
            i++;
        }
    }

    static void createSphere(std::vector<float>& vertices, std::vector<unsigned int>& indices, 
                            float radius = 0.5f, int sectorCount = 36, int stackCount = 18)
    {
        vertices.clear();
        indices.clear();

        float x, y, z, xy;
        float nx, ny, nz, lengthInv = 1.0f / radius;

        float sectorStep = 2 * PI / sectorCount;
        float stackStep = PI / stackCount;
        float sectorAngle, stackAngle;

        for (int i = 0; i <= stackCount; ++i)
        {
            stackAngle = PI / 2 - i * stackStep;
            xy = radius * cosf(stackAngle);
            y = radius * sinf(stackAngle);

            for (int j = 0; j <= sectorCount; ++j)
            {
                sectorAngle = j * sectorStep;

                x = xy * cosf(sectorAngle);
                z = xy * sinf(sectorAngle);
                vertices.push_back(x);
                vertices.push_back(y);
                vertices.push_back(z);

                nx = x * lengthInv;
                ny = y * lengthInv;
                nz = z * lengthInv;
                vertices.push_back(nx);
                vertices.push_back(ny);
                vertices.push_back(nz);
                
                // Fix mirroring by reversing the horizontal mapping
                float u = 1.0f - ((float)j / sectorCount);
                // Flip texture vertically to show right-side up
                float v = 1.0f - ((float)i / stackCount);
                
                vertices.push_back(u);
                vertices.push_back(v);
            }
        }

        int k1, k2;
        for (int i = 0; i < stackCount; ++i)
        {
            k1 = i * (sectorCount + 1);
            k2 = k1 + sectorCount + 1;

            for (int j = 0; j < sectorCount; ++j, ++k1, ++k2)
            {
                if (i != 0)
                {
                    indices.push_back(k1);
                    indices.push_back(k2);
                    indices.push_back(k1 + 1);
                }

                if (i != (stackCount - 1))
                {
                    indices.push_back(k1 + 1);
                    indices.push_back(k2);
                    indices.push_back(k2 + 1);
                }
            }
        }
    }

    static void createBezierSurface(std::vector<float>& vertices, std::vector<unsigned int>& indices, 
                                    const std::vector<glm::vec3>& CP /* 16 control points */, 
                                    int resolutionU = 10, int resolutionV = 10)
    {
        vertices.clear();
        indices.clear();

        auto blend1 = [](float t) { return (1.0f - t) * (1.0f - t) * (1.0f - t); };
        auto blend2 = [](float t) { return 3.0f * t * (1.0f - t) * (1.0f - t); };
        auto blend3 = [](float t) { return 3.0f * t * t * (1.0f - t); };
        auto blend4 = [](float t) { return t * t * t; };

        auto getPoint = [&](float u, float v) -> glm::vec3 {
            float bU[4] = { blend1(u), blend2(u), blend3(u), blend4(u) };
            float bV[4] = { blend1(v), blend2(v), blend3(v), blend4(v) };
            
            glm::vec3 result(0.0f);
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    result += CP[i * 4 + j] * bU[i] * bV[j];
                }
            }
            return result;
        };

        for (int i = 0; i <= resolutionU; i++) {
            float u = (float)i / resolutionU;
            for (int j = 0; j <= resolutionV; j++) {
                float v = (float)j / resolutionV;
                
                glm::vec3 p = getPoint(u, v);
                
                // Calculate normal
                float eps = 0.01f;
                glm::vec3 pu = getPoint(glm::min(u + eps, 1.0f), v) - getPoint(glm::max(u - eps, 0.0f), v);
                glm::vec3 pv = getPoint(u, glm::min(v + eps, 1.0f)) - getPoint(u, glm::max(v - eps, 0.0f));
                glm::vec3 normal = glm::normalize(glm::cross(pu, pv));
                
                vertices.push_back(p.x);
                vertices.push_back(p.y);
                vertices.push_back(p.z);
                vertices.push_back(normal.x);
                vertices.push_back(normal.y);
                vertices.push_back(normal.z);
                vertices.push_back(u);
                vertices.push_back(v);
            }
        }

        for (int i = 0; i < resolutionU; i++) {
            for (int j = 0; j < resolutionV; j++) {
                int start = i * (resolutionV + 1) + j;
                indices.push_back(start);
                indices.push_back(start + 1);
                indices.push_back(start + (resolutionV + 1));
                
                indices.push_back(start + 1);
                indices.push_back(start + (resolutionV + 1) + 1);
                indices.push_back(start + (resolutionV + 1));
            }
        }
    }

    static void createRuledSurface(std::vector<float>& vertices, std::vector<unsigned int>& indices, 
                                   const std::vector<glm::vec3>& curve1, 
                                   const std::vector<glm::vec3>& curve2,
                                   int resolutionV = 10)
    {
        vertices.clear();
        indices.clear();
        
        int resolutionU = curve1.size() - 1;
        
        for (int i = 0; i <= resolutionU; i++) {
            float u = (float)i / resolutionU;
            glm::vec3 p1 = curve1[i];
            glm::vec3 p2 = curve2[i];
            
            for (int j = 0; j <= resolutionV; j++) {
                float v = (float)j / resolutionV;
                glm::vec3 p = glm::mix(p1, p2, v);
                
                glm::vec3 pu = (i < resolutionU) ? (glm::mix(curve1[i+1], curve2[i+1], v) - p) : 
                               (p - glm::mix(curve1[i-1], curve2[i-1], v));
                glm::vec3 pv = p2 - p1;
                
                glm::vec3 cross_prod = glm::cross(pu, pv);
                glm::vec3 normal;
                if(glm::length(cross_prod) < 0.0001f) {
                    normal = glm::vec3(0.0f, 1.0f, 0.0f);
                } else {
                    normal = glm::normalize(cross_prod);
                }

                vertices.push_back(p.x);
                vertices.push_back(p.y);
                vertices.push_back(p.z);
                vertices.push_back(normal.x);
                vertices.push_back(normal.y);
                vertices.push_back(normal.z);
                vertices.push_back(u * 4.0f);
                vertices.push_back(v * 2.0f);
            }
        }

        for (int i = 0; i < resolutionU; i++) {
            for (int j = 0; j < resolutionV; j++) {
                int start = i * (resolutionV + 1) + j;
                indices.push_back(start);
                indices.push_back(start + 1);
                indices.push_back(start + (resolutionV + 1));
                
                indices.push_back(start + 1);
                indices.push_back(start + (resolutionV + 1) + 1);
                indices.push_back(start + (resolutionV + 1));
            }
        }
    }

    // Uniform cubic B-spline evaluation
    static glm::vec3 evaluateBSpline(const glm::vec3& p0, const glm::vec3& p1, const glm::vec3& p2, const glm::vec3& p3, float t)
    {
        float t2 = t * t;
        float t3 = t2 * t;

        float b0 = (1.0f - 3.0f * t + 3.0f * t2 - t3) / 6.0f;
        float b1 = (4.0f - 6.0f * t2 + 3.0f * t3) / 6.0f;
        float b2 = (1.0f + 3.0f * t + 3.0f * t2 - 3.0f * t3) / 6.0f;
        float b3 = t3 / 6.0f;

        return b0 * p0 + b1 * p1 + b2 * p2 + b3 * p3;
    }

    static void appendMesh(std::vector<float>& vertices, std::vector<unsigned int>& indices, 
                           const std::vector<float>& newV, const std::vector<unsigned int>& newI)
    {
        unsigned int offset = vertices.size() / 8;
        vertices.insert(vertices.end(), newV.begin(), newV.end());
        for(auto idx : newI) indices.push_back(idx + offset);
    }

    static void makeDoubleSided(std::vector<float>& verts, std::vector<unsigned int>& inds)
    {
        unsigned int idxOffset = verts.size() / 8;
        for(size_t k = 0; k < idxOffset * 8; k += 8) {
            verts.push_back(verts[k]); verts.push_back(verts[k+1]); verts.push_back(verts[k+2]);     
            verts.push_back(-verts[k+3]); verts.push_back(-verts[k+4]); verts.push_back(-verts[k+5]);    
            verts.push_back(verts[k+6]); verts.push_back(verts[k+7]);     
        }
        size_t indexCount = inds.size();
        for(size_t k = 0; k < indexCount; k += 3) {
            inds.push_back(inds[k] + idxOffset);
            inds.push_back(inds[k+2] + idxOffset);
            inds.push_back(inds[k+1] + idxOffset);
        }
    }

    static void createSailboatHull(std::vector<float>& vertices, std::vector<unsigned int>& indices)
    {
        vertices.clear(); indices.clear();
        int numSections = 30;
        int resV = 20;

        std::vector<std::vector<glm::vec3>> sec;
        for(int i=0; i<=numSections; i++){
            float t = (float)i / numSections; 
            float z = glm::mix(-4.0f, 5.0f, t); // Stern at -4, Bow at 5
            
            float w = sin(acos(t*2.0f - 1.0f));
            if (t == 0.0f) w = 0.4f; // Flat transom
            float width = 2.0f * w;
            
            float depth = 1.5f + sin(t * PI) * 1.5f;
            
            std::vector<glm::vec3> pts;
            glm::vec3 P0(-width, 1.0f + t*0.5f, z);
            glm::vec3 P1(-width * 0.8f, -depth * 0.5f, z);
            glm::vec3 P2(0.0f, -depth - 0.5f, z);
            glm::vec3 P3(width * 0.8f, -depth * 0.5f, z);
            glm::vec3 P4(width, 1.0f + t*0.5f, z);
            
            for(int j=0; j<=resV; j++){
                float v = (float)j / resV;
                float u = 1.0f - v;
                // quartic bezier
                glm::vec3 p = (u*u*u*u)*P0 + 4.0f*(u*u*u)*v*P1 + 6.0f*(u*u)*(v*v)*P2 + 4.0f*u*(v*v*v)*P3 + (v*v*v*v)*P4;
                pts.push_back(p);
            }
            sec.push_back(pts);
        }
        
        for(int i=0; i<numSections; i++){
            std::vector<float> rV; std::vector<unsigned int> rI;
            createRuledSurface(rV, rI, sec[i], sec[i+1], resV);
            unsigned int off = vertices.size() / 8;
            for(size_t k=0; k<rV.size(); k+=8){
                vertices.push_back(rV[k]); vertices.push_back(rV[k+1]); vertices.push_back(rV[k+2]);
                vertices.push_back(rV[k+3]); vertices.push_back(rV[k+4]); vertices.push_back(rV[k+5]);
                vertices.push_back((i + rV[k+6])/numSections * 4.0f); // u 
                vertices.push_back(rV[k+7] * 2.0f); // v
            }
            for(size_t k=0; k<rI.size(); k++) indices.push_back(rI[k]+off);
        }
        
        // Transom (Stern Cap)
        std::vector<glm::vec3> transom;
        glm::vec3 center(0.0f, 0.5f, -4.0f);
        unsigned int capBase = vertices.size()/8;
        vertices.push_back(center.x); vertices.push_back(center.y); vertices.push_back(center.z);
        vertices.push_back(0); vertices.push_back(0); vertices.push_back(-1);
        vertices.push_back(0.5f); vertices.push_back(0.5f);
        
        for(int j=0; j<=resV; j++){
            glm::vec3 p = sec[0][j];
            vertices.push_back(p.x); vertices.push_back(p.y); vertices.push_back(p.z);
            vertices.push_back(0); vertices.push_back(0); vertices.push_back(-1);
            vertices.push_back(j/(float)resV); vertices.push_back(0.0f);
        }
        for(int j=0; j<resV; j++){
            indices.push_back(capBase);
            indices.push_back(capBase + 1 + j);
            indices.push_back(capBase + 2 + j);
        }
    }

    static void createSailboatDeck(std::vector<float>& vertices, std::vector<unsigned int>& indices)
    {
        vertices.clear(); indices.clear();
        int numSections = 30;

        std::vector<glm::vec3> leftOuter, rightOuter;
        std::vector<glm::vec3> leftInner, rightInner;
        
        for(int i=0; i<=numSections; i++){
            float t = (float)i / numSections;
            float z = glm::mix(-4.0f, 5.0f, t);
            
            float w = sin(acos(t*2.0f - 1.0f));
            if (t == 0.0f) w = 0.4f;
            float outerW = 2.0f * w;
            float sheerY = 1.0f + t*0.5f;

            float innerW = outerW * 0.75f;
            float innerY = -0.5f; 
            
            if (t < 0.15f || t > 0.7f) {
                innerW = 0.0f;
                innerY = sheerY; 
            } else {
                float mixFactor = 0.0f;
                if(t < 0.2f) mixFactor = (0.2f - t) / 0.05f;
                if(t > 0.65f) mixFactor = (t - 0.65f) / 0.05f;
                innerY = glm::mix(-0.5f, sheerY, mixFactor);
                innerW = glm::mix(outerW * 0.75f, 0.0f, mixFactor);
            }
            
            leftOuter.push_back(glm::vec3(-outerW, sheerY, z));
            rightOuter.push_back(glm::vec3(outerW, sheerY, z));
            
            leftInner.push_back(glm::vec3(-innerW, innerY, z));
            rightInner.push_back(glm::vec3(innerW, innerY, z));
        }

        std::vector<float> vLV; std::vector<unsigned int> iLI;
        createRuledSurface(vLV, iLI, leftOuter, leftInner, 5);
        appendMesh(vertices, indices, vLV, iLI);
        
        std::vector<float> vRV; std::vector<unsigned int> iRI;
        createRuledSurface(vRV, iRI, leftInner, rightInner, 5);
        appendMesh(vertices, indices, vRV, iRI);

        std::vector<float> vFV; std::vector<unsigned int> iFI;
        createRuledSurface(vFV, iFI, rightInner, rightOuter, 5);
        appendMesh(vertices, indices, vFV, iFI);
    }

    static void createSailboatSail(std::vector<float>& vertices, std::vector<unsigned int>& indices)
    {
        vertices.clear(); indices.clear();
        int resU = 20;

        // MAIN SAIL
        std::vector<glm::vec3> mastCurveMain;
        std::vector<glm::vec3> outerCurveMain;
        
        for(int j = 0; j <= resU; ++j) {
            float t = (float)j / resU;
            float u = 1.0f - t;
            
            glm::vec3 M0(0.0f, 1.5f, -0.6f);
            glm::vec3 M1(0.0f, 4.0f, -0.6f);
            glm::vec3 M2(0.0f, 6.0f, -0.6f);
            mastCurveMain.push_back((u*u)*M0 + 2.0f*u*t*M1 + (t*t)*M2);
            
            glm::vec3 B0(0.0f, 2.0f, -4.5f);   
            glm::vec3 B1(-2.5f, 4.0f, -2.5f);   
            glm::vec3 B2(0.0f, 5.8f, -0.6f);    
            outerCurveMain.push_back((u*u)*B0 + 2.0f*u*t*B1 + (t*t)*B2);
        }
        std::vector<float> vM; std::vector<unsigned int> iM;
        createRuledSurface(vM, iM, mastCurveMain, outerCurveMain, resU);
        makeDoubleSided(vM, iM);
        appendMesh(vertices, indices, vM, iM);

        // JIB SAIL
        std::vector<glm::vec3> mastCurveJib;
        std::vector<glm::vec3> outerCurveJib;
        
        for(int j = 0; j <= resU; ++j) {
            float t = (float)j / resU;
            float u = 1.0f - t;
            
            glm::vec3 M0(0.0f, 2.0f, 4.5f);     
            glm::vec3 M1(0.0f, 3.5f, 2.0f);
            glm::vec3 M2(0.0f, 5.5f, -0.5f);    
            mastCurveJib.push_back((u*u)*M0 + 2.0f*u*t*M1 + (t*t)*M2);
            
            glm::vec3 B0(0.0f, 1.5f, -0.5f);    
            glm::vec3 B1(-2.0f, 2.5f, 1.5f);    
            glm::vec3 B2(0.0f, 5.5f, -0.5f);    
            outerCurveJib.push_back((u*u)*B0 + 2.0f*u*t*B1 + (t*t)*B2);
        }
        std::vector<float> vJ; std::vector<unsigned int> iJ;
        createRuledSurface(vJ, iJ, mastCurveJib, outerCurveJib, resU);
        makeDoubleSided(vJ, iJ);
        appendMesh(vertices, indices, vJ, iJ);
    }
    
    static void evaluateBezierCurve(const std::vector<glm::vec2>& ctrlPoints, int numSegments, std::vector<glm::vec2>& outputCurve)
    {
        outputCurve.clear();
        int n = ctrlPoints.size() - 1;
        
        auto nCr = [](int n, int r) -> int {
            if (r > n) return 0;
            if (r * 2 > n) r = n - r;
            if (r == 0) return 1;
            int result = n;
            for (int i = 2; i <= r; ++i) {
                result *= (n - i + 1);
                result /= i;
            }
            return result;
        };

        for (int i = 0; i <= numSegments; ++i)
        {
            float t = (float)i / numSegments;
            glm::vec2 p(0.0f);
            for (int j = 0; j <= n; ++j)
            {
                float blend = nCr(n, j) * powf(t, j) * powf(1 - t, n - j);
                p += ctrlPoints[j] * blend;
            }
            outputCurve.push_back(p);
        }
    }

    static void createSurfaceOfRevolution(std::vector<float>& vertices, std::vector<unsigned int>& indices, 
                                          const std::vector<glm::vec2>& ctrlPoints /* 2D profile curve, x=radius, y=height */, 
                                          int nt = 30, int ntheta = 30)
    {
        vertices.clear();
        indices.clear();

        std::vector<glm::vec2> profile;
        evaluateBezierCurve(ctrlPoints, nt, profile);

        float dtheta = 2.0f * PI / ntheta;

        for (int i = 0; i <= nt; ++i) 
        {
            float r = profile[i].x; // radius
            float y = profile[i].y; // height
            
            // Approximate tangent for normals
            glm::vec2 tangent;
            if (i < nt) {
                tangent = profile[i+1] - profile[i];
            } else {
                tangent = profile[i] - profile[i-1];
            }
            glm::vec2 normal2D(-tangent.y, tangent.x);
            if (glm::length(normal2D) > 0.0001f) normal2D = glm::normalize(normal2D);

            float theta = 0.0f;
            for (int j = 0; j <= ntheta; ++j)
            {
                float cosa = cos(theta);
                float sina = sin(theta);
                
                float x = r * cosa;
                float z = -r * sina;

                vertices.push_back(x);
                vertices.push_back(y);
                vertices.push_back(z);

                // Normal vector
                float nx = normal2D.x * cosa;
                float ny = normal2D.y;
                float nz = -normal2D.x * sina;
                
                // normalize (just to be safe)
                float len = sqrt(nx*nx + ny*ny + nz*nz);
                if (len > 0.0001f) {
                    nx /= len; ny /= len; nz /= len;
                } else {
                    nx = 0; ny = 1; nz = 0;
                }

                vertices.push_back(nx);
                vertices.push_back(ny);
                vertices.push_back(nz);

                // UVs
                float u = (float)j / ntheta;
                float v = (float)i / nt;
                vertices.push_back(u);
                vertices.push_back(v);

                theta += dtheta;
            }
        }

        for (int i = 0; i < nt; ++i)
        {
            int k1 = i * (ntheta + 1);
            int k2 = k1 + ntheta + 1;

            for (int j = 0; j < ntheta; ++j, ++k1, ++k2)
            {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);

                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    static void addTransformedCylinder(std::vector<float>& vertices, std::vector<unsigned int>& indices,
                                       float radius, float height, int sectorCount, const glm::mat4& transform)
    {
        unsigned int baseIndex = vertices.size() / 8;
        float halfHeight = height / 2.0f;
        float sectorStep = 2 * PI / sectorCount;

        for (int i = 0; i <= 1; ++i)
        {
            float yLocal = -halfHeight + i * height;
            float v = 1.0f - i;

            for (int j = 0; j <= sectorCount; ++j)
            {
                float sectorAngle = j * sectorStep;
                float xLocal = radius * cosf(sectorAngle);
                float zLocal = radius * sinf(sectorAngle);

                glm::vec4 pos = transform * glm::vec4(xLocal, yLocal, zLocal, 1.0f);
                glm::vec3 normalLocal = glm::normalize(glm::vec3(xLocal, 0.0f, zLocal));
                
                glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(transform)));
                glm::vec3 normal = normalMatrix * normalLocal;
                if (glm::length(normal) > 0.0001f) normal = glm::normalize(normal);

                vertices.push_back(pos.x);
                vertices.push_back(pos.y);
                vertices.push_back(pos.z);

                vertices.push_back(normal.x);
                vertices.push_back(normal.y);
                vertices.push_back(normal.z);

                float u = (float)j / sectorCount;
                vertices.push_back(u);
                vertices.push_back(v);
            }
        }

        for (int j = 0; j < sectorCount; ++j)
        {
            int k1 = j;
            int k2 = j + sectorCount + 1;

            indices.push_back(baseIndex + k1);
            indices.push_back(baseIndex + k1 + 1);
            indices.push_back(baseIndex + k2);

            indices.push_back(baseIndex + k2);
            indices.push_back(baseIndex + k1 + 1);
            indices.push_back(baseIndex + k2 + 1);
        }
    }

    static void addTransformedLeaf(std::vector<float>& vertices, std::vector<unsigned int>& indices,
                                   std::vector<float>& leafVertices, std::vector<unsigned int>& leafIndices,
                                   const glm::mat4& transform)
    {
        // Procedural diamond/kite-shaped leaf
        unsigned int baseIndex = leafVertices.size() / 8;
        
        // Define simple local leaf vertices (diamond quad)
        std::vector<glm::vec3> localVerts = {
            glm::vec3(0.0f, 0.0f, 0.0f),    // Base
            glm::vec3(0.5f, 0.5f, 0.05f),   // Right
            glm::vec3(0.0f, 1.5f, 0.0f),    // Tip
            glm::vec3(-0.5f, 0.5f, 0.05f)   // Left
        };
        
        std::vector<glm::vec3> localNormals = {
            glm::vec3(0.0f, 0.0f, 1.0f),
            glm::vec3(0.3f, 0.0f, 1.0f),
            glm::vec3(0.0f, 0.0f, 1.0f),
            glm::vec3(-0.3f, 0.0f, 1.0f)
        };
        
        std::vector<glm::vec2> localUVs = {
            glm::vec2(0.5f, 0.0f),
            glm::vec2(1.0f, 0.5f),
            glm::vec2(0.5f, 1.0f),
            glm::vec2(0.0f, 0.5f)
        };

        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(transform)));

        for(size_t i=0; i<localVerts.size(); ++i) {
            glm::vec4 pos = transform * glm::vec4(localVerts[i], 1.0f);
            glm::vec3 dNorm = glm::normalize(localNormals[i]);
            glm::vec3 normal = normalMatrix * dNorm;
            if (glm::length(normal) > 0.0001f) normal = glm::normalize(normal);

            leafVertices.push_back(pos.x);
            leafVertices.push_back(pos.y);
            leafVertices.push_back(pos.z);

            leafVertices.push_back(normal.x);
            leafVertices.push_back(normal.y);
            leafVertices.push_back(normal.z);

            leafVertices.push_back(localUVs[i].x);
            leafVertices.push_back(localUVs[i].y);
        }

        // Two triangles for the diamond front
        leafIndices.push_back(baseIndex + 0); leafIndices.push_back(baseIndex + 1); leafIndices.push_back(baseIndex + 2);
        leafIndices.push_back(baseIndex + 0); leafIndices.push_back(baseIndex + 2); leafIndices.push_back(baseIndex + 3);
        
        // Two triangles for the diamond back
        leafIndices.push_back(baseIndex + 0); leafIndices.push_back(baseIndex + 2); leafIndices.push_back(baseIndex + 1);
        leafIndices.push_back(baseIndex + 0); leafIndices.push_back(baseIndex + 3); leafIndices.push_back(baseIndex + 2);
    }

    static void buildTreeRecursive(std::vector<float>& vertices, std::vector<unsigned int>& indices,
                                   std::vector<float>& leafVertices, std::vector<unsigned int>& leafIndices,
                                   int depth, float radius, float height, const glm::mat4& transform)
    {
        if (depth == 0) {
            // Reached branch tip, add a tuft of leaves
            glm::mat4 topTransform = glm::translate(transform, glm::vec3(0.0f, height, 0.0f));
            for(int i=0; i<3; ++i) {
                glm::mat4 leafRot = glm::rotate(topTransform, glm::radians(120.0f * i), glm::vec3(0.0f, 1.0f, 0.0f));
                leafRot = glm::rotate(leafRot, glm::radians(30.0f), glm::vec3(1.0f, 0.0f, 0.0f));
                addTransformedLeaf(vertices, indices, leafVertices, leafIndices, leafRot);
            }
            return;
        }

        // Cylinder offset so base is at local origin
        glm::mat4 cylTransform = glm::translate(transform, glm::vec3(0.0f, height / 2.0f, 0.0f));
        addTransformedCylinder(vertices, indices, radius, height, 6, cylTransform);

        // Next branch tip
        glm::mat4 topTransform = glm::translate(transform, glm::vec3(0.0f, height, 0.0f));
        
        float nextRadius = radius * 0.7f;
        float nextHeight = height * 0.75f;

        // Branch 1
        glm::mat4 t1 = glm::rotate(topTransform, glm::radians(35.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        buildTreeRecursive(vertices, indices, leafVertices, leafIndices, depth - 1, nextRadius, nextHeight, t1);

        // Branch 2
        glm::mat4 t2 = glm::rotate(topTransform, glm::radians(35.0f), glm::vec3(0.0f, 0.0f, -1.0f));
        t2 = glm::rotate(t2, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        buildTreeRecursive(vertices, indices, leafVertices, leafIndices, depth - 1, nextRadius, nextHeight, t2);

        // Branch 3
        glm::mat4 t3 = glm::rotate(topTransform, glm::radians(35.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        t3 = glm::rotate(t3, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        buildTreeRecursive(vertices, indices, leafVertices, leafIndices, depth - 1, nextRadius, nextHeight, t3);
        
        // Branch 4
        glm::mat4 t4 = glm::rotate(topTransform, glm::radians(35.0f), glm::vec3(-1.0f, 0.0f, 0.0f));
        t4 = glm::rotate(t4, glm::radians(270.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        buildTreeRecursive(vertices, indices, leafVertices, leafIndices, depth - 1, nextRadius, nextHeight, t4);
    }

    static void createFractalTree(std::vector<float>& branchVertices, std::vector<unsigned int>& branchIndices,
                                  std::vector<float>& leafVertices, std::vector<unsigned int>& leafIndices,
                                  int depth = 5, float baseRadius = 0.5f, float baseHeight = 5.0f)
    {
        branchVertices.clear();
        branchIndices.clear();
        leafVertices.clear();
        leafIndices.clear();
        buildTreeRecursive(branchVertices, branchIndices, leafVertices, leafIndices, depth, baseRadius, baseHeight, glm::mat4(1.0f));
    }

    static void createProceduralShield(std::vector<float>& vertices, std::vector<unsigned int>& indices)
    {
        std::vector<glm::vec2> profile = {
            glm::vec2(0.0f, 0.2f),
            glm::vec2(0.5f, 0.4f),
            glm::vec2(1.0f, 0.1f),
            glm::vec2(1.0f, 0.0f)
        };
        createSurfaceOfRevolution(vertices, indices, profile, profile.size() - 1, 36);
    }

    // CHESS PIECES (Start at 0.0, end at 0.0 to ensure solid sealed geometry)
    static void createProceduralPawn(std::vector<float>& vertices, std::vector<unsigned int>& indices)
    {
        std::vector<glm::vec2> profile = {
            glm::vec2(0.0f, 0.0f), glm::vec2(0.5f, 0.0f), glm::vec2(0.5f, 0.2f),
            glm::vec2(0.4f, 0.3f), glm::vec2(0.3f, 0.4f), glm::vec2(0.2f, 1.0f),
            glm::vec2(0.35f, 1.1f), glm::vec2(0.35f, 1.2f), glm::vec2(0.15f, 1.3f),
            glm::vec2(0.35f, 1.5f), glm::vec2(0.35f, 1.7f), glm::vec2(0.0f, 1.8f)
        };
        createSurfaceOfRevolution(vertices, indices, profile, 20, 36);
    }

    static void createProceduralRook(std::vector<float>& vertices, std::vector<unsigned int>& indices)
    {
        std::vector<glm::vec2> profile = {
            glm::vec2(0.0f, 0.0f), glm::vec2(0.5f, 0.0f), glm::vec2(0.5f, 0.3f),
            glm::vec2(0.45f, 0.4f), glm::vec2(0.35f, 1.5f), glm::vec2(0.45f, 1.6f),
            glm::vec2(0.5f, 1.7f), glm::vec2(0.5f, 2.0f), glm::vec2(0.3f, 2.0f),
            glm::vec2(0.3f, 1.8f), glm::vec2(0.0f, 1.8f)
        };
        createSurfaceOfRevolution(vertices, indices, profile, 20, 36);
    }

    static void createProceduralBishop(std::vector<float>& vertices, std::vector<unsigned int>& indices)
    {
        std::vector<glm::vec2> profile = {
            glm::vec2(0.0f, 0.0f), glm::vec2(0.5f, 0.0f), glm::vec2(0.5f, 0.2f),
            glm::vec2(0.4f, 0.3f), glm::vec2(0.25f, 0.4f), glm::vec2(0.15f, 1.5f),
            glm::vec2(0.3f, 1.6f), glm::vec2(0.3f, 1.7f), glm::vec2(0.2f, 1.75f),
            glm::vec2(0.35f, 2.0f), glm::vec2(0.1f, 2.4f), glm::vec2(0.1f, 2.5f),
            glm::vec2(0.0f, 2.6f)
        };
        createSurfaceOfRevolution(vertices, indices, profile, 25, 36);
    }

    static void createProceduralQueen(std::vector<float>& vertices, std::vector<unsigned int>& indices)
    {
        std::vector<glm::vec2> profile = {
            glm::vec2(0.0f, 0.0f), glm::vec2(0.6f, 0.0f), glm::vec2(0.6f, 0.3f),
            glm::vec2(0.5f, 0.4f), glm::vec2(0.45f, 0.6f), glm::vec2(0.25f, 2.0f),
            glm::vec2(0.5f, 2.1f), glm::vec2(0.5f, 2.2f), glm::vec2(0.3f, 2.3f),
            glm::vec2(0.45f, 2.8f), glm::vec2(0.3f, 3.0f), glm::vec2(0.1f, 2.85f),
            glm::vec2(0.0f, 2.9f)
        };
        createSurfaceOfRevolution(vertices, indices, profile, 25, 36);
    }

    static void createProceduralKing(std::vector<float>& vertices, std::vector<unsigned int>& indices)
    {
        std::vector<glm::vec2> profile = {
            glm::vec2(0.0f, 0.0f), glm::vec2(0.6f, 0.0f), glm::vec2(0.6f, 0.3f),
            glm::vec2(0.5f, 0.4f), glm::vec2(0.45f, 0.6f), glm::vec2(0.3f, 2.0f),
            glm::vec2(0.55f, 2.1f), glm::vec2(0.55f, 2.3f), glm::vec2(0.2f, 2.5f),
            glm::vec2(0.4f, 2.7f), glm::vec2(0.2f, 2.9f), glm::vec2(0.1f, 3.1f),
            glm::vec2(0.1f, 3.3f), glm::vec2(0.0f, 3.35f)
        };
        createSurfaceOfRevolution(vertices, indices, profile, 25, 36);
    }

    static void createProceduralWaterDrop(std::vector<float>& vertices, std::vector<unsigned int>& indices)
    {
        std::vector<glm::vec2> profile = {
            glm::vec2(0.0f, 1.0f),    // Tip (top)
            glm::vec2(0.08f, 0.6f),
            glm::vec2(0.2f, 0.1f),
            glm::vec2(0.35f, -0.3f),  // Widest part
            glm::vec2(0.25f, -0.6f),
            glm::vec2(0.0f, -0.7f)    // Rounded bottom
        };
        createSurfaceOfRevolution(vertices, indices, profile, 15, 24);
    }

    static bool loadOBJ(const char* path, std::vector<float>& out_data, std::vector<unsigned int>& out_indices)
    {
        // First check if it's actually a binary STL disguised as .obj
        {
            std::ifstream fileBinary(path, std::ios::binary);
            if (fileBinary.is_open()) {
                fileBinary.seekg(0, std::ios::end);
                std::streamsize fileSize = fileBinary.tellg();
                if (fileSize >= 84) {
                    fileBinary.seekg(80, std::ios::beg);
                    uint32_t numTriangles;
                    fileBinary.read(reinterpret_cast<char*>(&numTriangles), sizeof(uint32_t));
                    
                    if (fileSize == 84 + numTriangles * 50) {
                        // It is a binary STL
                        out_data.reserve(numTriangles * 3 * 8);
                        out_indices.reserve(numTriangles * 3);
                        unsigned int currentIndex = 0;
                        
                        for (uint32_t i = 0; i < numTriangles; i++) {
                            float normal[3];
                            fileBinary.read(reinterpret_cast<char*>(normal), 12);
                            
                            for (int v = 0; v < 3; v++) {
                                float vertex[3];
                                fileBinary.read(reinterpret_cast<char*>(vertex), 12);
                                
                                out_data.push_back(vertex[0]);
                                out_data.push_back(vertex[1]);
                                out_data.push_back(vertex[2]);
                                out_data.push_back(normal[0]);
                                out_data.push_back(normal[1]);
                                out_data.push_back(normal[2]);
                                out_data.push_back(0.0f); // default UV
                                out_data.push_back(0.0f);
                                
                                out_indices.push_back(currentIndex++);
                            }
                            uint16_t attributeByteCount;
                            fileBinary.read(reinterpret_cast<char*>(&attributeByteCount), 2);
                        }
                        return true;
                    }
                }
            }
        }

        std::vector<glm::vec3> temp_vertices;
        std::vector<glm::vec2> temp_uvs;
        std::vector<glm::vec3> temp_normals;

        std::ifstream file(path);
        if (!file.is_open()) {
            std::cerr << "Failed to open OBJ file: " << path << std::endl;
            return false;
        }

        std::string line;
        unsigned int currentIndex = 0;
        
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string type;
            if (!(iss >> type)) continue;
            
            if (type == "v") {
                glm::vec3 v;
                iss >> v.x >> v.y >> v.z;
                temp_vertices.push_back(v);
            } else if (type == "vt") {
                glm::vec2 vt;
                iss >> vt.x >> vt.y;
                temp_uvs.push_back(vt);
            } else if (type == "vn") {
                glm::vec3 vn;
                iss >> vn.x >> vn.y >> vn.z;
                temp_normals.push_back(vn);
            } else if (type == "f") {
                std::vector<std::string> faceVertices;
                std::string vertexStr;
                while (iss >> vertexStr) faceVertices.push_back(vertexStr);
                
                glm::vec3 defaultNorm(0.0f, 1.0f, 0.0f);
                if (temp_normals.empty() && faceVertices.size() >= 3) {
                    auto getPos = [&](const std::string& vData) {
                        std::istringstream viss(vData);
                        std::string vIdxStr;
                        std::getline(viss, vIdxStr, '/');
                        return temp_vertices[vIdxStr.empty() ? 0 : std::stoi(vIdxStr) - 1];
                    };
                    glm::vec3 v0 = getPos(faceVertices[0]);
                    glm::vec3 v1 = getPos(faceVertices[1]);
                    glm::vec3 v2 = getPos(faceVertices[2]);
                    glm::vec3 edge1 = v1 - v0;
                    glm::vec3 edge2 = v2 - v0;
                    glm::vec3 crossP = glm::cross(edge1, edge2);
                    if (glm::length(crossP) > 0.0001f) {
                        defaultNorm = glm::normalize(crossP);
                    }
                }

                auto processVertex = [&](const std::string& vertexData) {
                    std::istringstream viss(vertexData);
                    std::string vIdxStr, vtIdxStr, vnIdxStr;
                    std::getline(viss, vIdxStr, '/');
                    std::getline(viss, vtIdxStr, '/');
                    std::getline(viss, vnIdxStr, '/');

                    int vIdx = vIdxStr.empty() ? 0 : std::stoi(vIdxStr) - 1;
                    int vtIdx = vtIdxStr.empty() ? 0 : std::stoi(vtIdxStr) - 1;
                    int vnIdx = vnIdxStr.empty() ? -1 : std::stoi(vnIdxStr) - 1;

                    glm::vec3 vert = temp_vertices[vIdx];
                    glm::vec3 norm = (!temp_normals.empty() && vnIdx >= 0) ? temp_normals[vnIdx] : defaultNorm;
                    glm::vec2 uv = (!temp_uvs.empty() && vtIdx >= 0) ? temp_uvs[vtIdx] : glm::vec2(0.0f, 0.0f);

                    out_data.push_back(vert.x); out_data.push_back(vert.y); out_data.push_back(vert.z);
                    out_data.push_back(norm.x); out_data.push_back(norm.y); out_data.push_back(norm.z);
                    out_data.push_back(uv.x);   out_data.push_back(uv.y);

                    out_indices.push_back(currentIndex++);
                };

                // Triangulate face handles quads (NGon)
                for (size_t i = 1; i < faceVertices.size() - 1; ++i) {
                    processVertex(faceVertices[0]);
                    processVertex(faceVertices[i]);
                    processVertex(faceVertices[i + 1]);
                }
            }
        }
        return true;
    }
};

#endif
