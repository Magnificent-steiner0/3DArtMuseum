#ifndef CUSTOMTRANSFORM_H
#define CUSTOMTRANSFORM_H

#include <glm/glm.hpp>
#include <cmath>

namespace CustomTransform
{
    // Pure C++ vector (GLM-free)
    struct Vec3
    {
        float x, y, z;
        
        Vec3(float _x = 0.0f, float _y = 0.0f, float _z = 0.0f) : x(_x), y(_y), z(_z) {}
        
        float length() const
        {
            return std::sqrt(x * x + y * y + z * z);
        }
        
        Vec3 normalize() const
        {
            float len = length();
            if (len > 0.00001f)
                return Vec3(x / len, y / len, z / len);
            return Vec3(0, 0, 0);
        }
    };
    
    // Pure C++ 4x4 matrix (GLM-free)
    struct Mat4
    {
        float m[4][4];
        
        Mat4()
        {
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++)
                    m[i][j] = (i == j) ? 1.0f : 0.0f;
        }
        
        glm::mat4 toGLM() const
        {
            glm::mat4 result;
            for (int col = 0; col < 4; col++)
                for (int row = 0; row < 4; row++)
                    result[col][row] = m[row][col];
            return result;
        }
        
        static Mat4 fromGLM(const glm::mat4& glmMat)
        {
            Mat4 result;
            for (int col = 0; col < 4; col++)
                for (int row = 0; row < 4; row++)
                    result.m[row][col] = glmMat[col][row];
            return result;
        }
        
        Mat4 operator*(const Mat4& other) const
        {
            Mat4 result;
            for (int i = 0; i < 4; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    result.m[i][j] = 0.0f;
                    for (int k = 0; k < 4; k++)
                        result.m[i][j] += m[i][k] * other.m[k][j];
                }
            }
            return result;
        }
    };
    
    // PURE GLM-FREE ROTATION using Rodrigues' formula
    Mat4 rotateCustom(const Mat4& matrix, float angle, const Vec3& axis)
    {
        Vec3 normalizedAxis = axis.normalize();
        
        float x = normalizedAxis.x;
        float y = normalizedAxis.y;
        float z = normalizedAxis.z;
        
        float cosAngle = std::cos(angle);
        float sinAngle = std::sin(angle);
        float oneMinusCos = 1.0f - cosAngle;
        
        Mat4 rotationMatrix;
        
        rotationMatrix.m[0][0] = cosAngle + x * x * oneMinusCos;
        rotationMatrix.m[0][1] = x * y * oneMinusCos - z * sinAngle;
        rotationMatrix.m[0][2] = x * z * oneMinusCos + y * sinAngle;
        rotationMatrix.m[0][3] = 0.0f;
        
        rotationMatrix.m[1][0] = x * y * oneMinusCos + z * sinAngle;
        rotationMatrix.m[1][1] = cosAngle + y * y * oneMinusCos;
        rotationMatrix.m[1][2] = y * z * oneMinusCos - x * sinAngle;
        rotationMatrix.m[1][3] = 0.0f;
        
        rotationMatrix.m[2][0] = x * z * oneMinusCos - y * sinAngle;
        rotationMatrix.m[2][1] = y * z * oneMinusCos + x * sinAngle;
        rotationMatrix.m[2][2] = cosAngle + z * z * oneMinusCos;
        rotationMatrix.m[2][3] = 0.0f;
        
        rotationMatrix.m[3][0] = 0.0f;
        rotationMatrix.m[3][1] = 0.0f;
        rotationMatrix.m[3][2] = 0.0f;
        rotationMatrix.m[3][3] = 1.0f;
        
        return matrix * rotationMatrix;
    }
    
    // Wrapper for GLM compatibility
    glm::mat4 rotate(const glm::mat4& matrix, float angle, const glm::vec3& axis)
    {
        Mat4 customMatrix = Mat4::fromGLM(matrix);
        Vec3 customAxis(axis.x, axis.y, axis.z);
        Mat4 result = rotateCustom(customMatrix, angle, customAxis);
        return result.toGLM();
    }
}

#endif
