#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};
uniform Material material;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;
uniform sampler2D diffuseMap;

uniform sampler2D shadowMap;
in vec4 FragPosLightSpace;

float ShadowCalculation(vec4 fragPosLightSpace) {
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;
    float closestDepth = texture(shadowMap, projCoords.xy).r; 
    float currentDepth = projCoords.z;
    float bias = 0.005;
    return (currentDepth - bias) > closestDepth  ? 1.0 : 0.0;
}

void main() 
{
    vec3 texColor = texture(diffuseMap, TexCoord).rgb;

    vec3 ambient = material.ambient * lightColor * 0.2;

    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = material.diffuse * diff * lightColor;

    vec3 result = (ambient + diffuse) * texColor;
    FragColor = vec4(result, 1.0);

    float shadow = ShadowCalculation(FragPosLightSpace);
    FragColor = (1.0 - shadow) * vec4(result, 1.0);
}