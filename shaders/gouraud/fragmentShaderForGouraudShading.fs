#version 330 core

in vec4 LightingColor;
in vec2 TexCoords;
out vec4 FragColor;

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
    sampler2D diffuseMap;
    bool hasTexture;
};

uniform Material material;
uniform int blendMode; // 0: Normal, 1: Simple Texture, 2: Blended Texture

void main()
{
    if (blendMode == 5) {
        if (material.hasTexture) {
            FragColor = vec4(vec3(texture(material.diffuseMap, TexCoords)) * material.diffuse, 1.0);
        } else {
            FragColor = vec4(material.diffuse, 1.0);
        }
        return;
    }

    if (material.hasTexture) {
        vec4 texColor = texture(material.diffuseMap, TexCoords);
        // Note: Gouraud already has material.diffuse baked in LightingColor
        // This is a simple approximation
        FragColor = texColor * LightingColor;
    } else {
        FragColor = LightingColor;
    }
}
