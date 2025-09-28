#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec4 FragPosLightSpace;

uniform vec3 viewPos;
uniform vec3 lightPos;
uniform vec3 lightColor;

uniform sampler2D diffuseMap;
uniform sampler2D screenEmissionMap;
uniform sampler2D shadowMap;

struct Material {
    vec3 ambient;
    vec3 diffuse;
    float shininess;
};
uniform Material material;

float ShadowCalculation(vec4 fragPosLightSpace) {
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;
    float closestDepth = texture(shadowMap, projCoords.xy).r;
    float currentDepth = projCoords.z;
    float bias = 0.005;
    return (currentDepth - bias) > closestDepth ? 1.0 : 0.0;
}

void main()
{
    // Текстура
    vec3 texColor = texture(diffuseMap, TexCoords).rgb;
    vec3 emission = texture(screenEmissionMap, TexCoords).rgb;

    // Амбиентное освещение
    vec3 ambient = material.ambient * lightColor * 0.2;

    // Диффузное освещение
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = material.diffuse * diff * lightColor;

    // Итоговый цвет без учета теней
    vec3 result = (ambient + diffuse) * texColor + emission;

    // Тени
    float shadow = ShadowCalculation(FragPosLightSpace);
    vec3 finalColor = (1.0 - shadow) * result;

    FragColor = vec4(finalColor, 1.0);
}