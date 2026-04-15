#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>
#include <vector>

class Mesh
{
public:
    unsigned int VAO, VBO, EBO;
    unsigned int vertexCount;
    unsigned int indexCount;
    bool useIndices;

    Mesh()
        : VAO(0), VBO(0), EBO(0), vertexCount(0), indexCount(0), useIndices(false)
    {
    }

    ~Mesh()
    {
        if (VAO != 0) glDeleteVertexArrays(1, &VAO);
        if (VBO != 0) glDeleteBuffers(1, &VBO);
        if (EBO != 0) glDeleteBuffers(1, &EBO);
    }

    void setupMesh(const std::vector<float>& vertices, const std::vector<unsigned int>& indices = std::vector<unsigned int>())
    {
        useIndices = !indices.empty();
        vertexCount = vertices.size() / 8;
        indexCount = indices.size();

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

        if (useIndices)
        {
            glGenBuffers(1, &EBO);
            // Upload index data
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                         indices.size() * sizeof(unsigned int),
                         indices.data(), GL_STATIC_DRAW);
        }

        // Position attribute (location = 0)
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                             8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        // Normal attribute (location = 1)
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
                             8 * sizeof(float),
                             (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        // Texture Coordinate attribute (location = 2)
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE,
                             8 * sizeof(float),
                             (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);

        glBindVertexArray(0);
    }

    void draw() const
    {
        glBindVertexArray(VAO);
        if (useIndices)
        {
            glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
        }
        else
        {
            glDrawArrays(GL_TRIANGLES, 0, vertexCount);
        }
        glBindVertexArray(0);
    }
};

#endif
