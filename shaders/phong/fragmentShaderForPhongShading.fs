#version 330 core

out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoords;

#define MAX_POINT_LIGHTS 5

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
    sampler2D diffuseMap;
    bool hasTexture;
};

struct DirectionalLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float k_c;
    float k_l;
    float k_q;
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float cutOff;
    float constant;
    float linear;
    float quadratic;
};

struct ComponentsEnabled {
    bool ambient;
    bool diffuse;
    bool specular;
};

uniform vec3 viewPos;
uniform Material material;
uniform DirectionalLight dirLight;
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform SpotLight spotLights[2];
uniform int numSpotLights;
uniform int numPointLights;
uniform ComponentsEnabled componentsEnabled;
uniform int blendMode; // 0: Normal, 1: Simple Texture, 2: Blended Texture

vec3 CalcDirectionalLight(DirectionalLight light, vec3 N, vec3 V, vec3 matDiffuse, vec3 matAmbient);
vec3 CalcPointLight(PointLight light, vec3 N, vec3 Pos, vec3 V, vec3 matDiffuse, vec3 matAmbient);
vec3 CalcSpotLight(SpotLight light, vec3 N, vec3 Pos, vec3 V, vec3 matDiffuse, vec3 matAmbient);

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

    vec3 N = normalize(Normal);
    vec3 V = normalize(viewPos - FragPos);
    
    vec3 matDiffuse = material.diffuse;
    if (material.hasTexture) {
        if (blendMode == 2) {
            matDiffuse = vec3(texture(material.diffuseMap, TexCoords)) * material.diffuse;
        } else {
            matDiffuse = vec3(texture(material.diffuseMap, TexCoords));
        }
    }
    vec3 matAmbient = material.hasTexture ? matDiffuse * 0.3 : material.ambient; // approximation
    
    vec3 result = vec3(0.0);
    
    result += CalcDirectionalLight(dirLight, N, V, matDiffuse, matAmbient);
    
    for(int i = 0; i < numPointLights && i < MAX_POINT_LIGHTS; i++)
        result += CalcPointLight(pointLights[i], N, FragPos, V, matDiffuse, matAmbient);
    
    for(int i = 0; i < numSpotLights && i < 2; i++)
        result += CalcSpotLight(spotLights[i], N, FragPos, V, matDiffuse, matAmbient);
    
    FragColor = vec4(result, 1.0);
}

vec3 CalcDirectionalLight(DirectionalLight light, vec3 N, vec3 V, vec3 matDiffuse, vec3 matAmbient)
{
    vec3 L = normalize(-light.direction);
    vec3 R = reflect(-L, N);
    
    vec3 ambient = matAmbient * light.ambient;
    vec3 diffuse = matDiffuse * max(dot(N, L), 0.0) * light.diffuse;
    vec3 specular = material.specular * pow(max(dot(V, R), 0.0), material.shininess) * light.specular;
    
    if (!componentsEnabled.ambient) ambient = vec3(0.0);
    if (!componentsEnabled.diffuse) diffuse = vec3(0.0);
    if (!componentsEnabled.specular) specular = vec3(0.0);
    
    return (ambient + diffuse + specular);
}

vec3 CalcPointLight(PointLight light, vec3 N, vec3 Pos, vec3 V, vec3 matDiffuse, vec3 matAmbient)
{
    vec3 L = normalize(light.position - Pos);
    vec3 R = reflect(-L, N);
    
    float d = length(light.position - Pos);
    float attenuation = 1.0 / (light.k_c + light.k_l * d + light.k_q * d * d);
    
    vec3 ambient = matAmbient * light.ambient;
    vec3 diffuse = matDiffuse * max(dot(N, L), 0.0) * light.diffuse;
    vec3 specular = material.specular * pow(max(dot(V, R), 0.0), material.shininess) * light.specular;
    
    if (!componentsEnabled.ambient) ambient = vec3(0.0);
    if (!componentsEnabled.diffuse) diffuse = vec3(0.0);
    if (!componentsEnabled.specular) specular = vec3(0.0);
    
    ambient *= attenuation;
    diffuse *= attenuation;
    specular *= attenuation;
    
    return (ambient + diffuse + specular);
}

vec3 CalcSpotLight(SpotLight light, vec3 N, vec3 Pos, vec3 V, vec3 matDiffuse, vec3 matAmbient)
{
    vec3 L = normalize(light.position - Pos);
    vec3 R = reflect(-L, N);
    
    float theta = dot(L, normalize(-light.direction));
    
    if(theta > light.cutOff)
    {
        float d = length(light.position - Pos);
        float attenuation = 1.0 / (light.constant + light.linear * d + light.quadratic * d * d);
        
        vec3 ambient = matAmbient * light.ambient;
        vec3 diffuse = matDiffuse * max(dot(N, L), 0.0) * light.diffuse;
        vec3 specular = material.specular * pow(max(dot(V, R), 0.0), material.shininess) * light.specular;
        
        if (!componentsEnabled.ambient) ambient = vec3(0.0);
        if (!componentsEnabled.diffuse) diffuse = vec3(0.0);
        if (!componentsEnabled.specular) specular = vec3(0.0);
        
        ambient *= attenuation;
        diffuse *= attenuation;
        specular *= attenuation;
        
        return (ambient + diffuse + specular);
    }
    else
    {
        return matAmbient * light.ambient * (componentsEnabled.ambient ? 1.0 : 0.0);
    }
}



