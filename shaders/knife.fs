//lamp.fs

#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

uniform vec3 viewPos;
uniform vec3 lightPos;      // Позиция источника (лампа)
uniform vec3 lightDir;      // Направление вниз (нормализованное)
uniform float cutOff;       // cos(угла) внутреннего
uniform float outerCutOff;  // cos(угла) внешнего (затухание)
uniform vec3 lightColor;

uniform sampler2D diffuseMap;
uniform samplerCube skybox;
uniform float metallic;

void main() 
{
    vec3 I = normalize(FragPos - viewPos);
    vec3 R = reflect(I, normalize(Normal));
    vec3 reflection = texture(skybox, R).rgb;

    vec3 texColor = texture(diffuseMap, TexCoord).rgb;

    vec3 norm = normalize(Normal);
    vec3 lightVec = normalize(lightPos - FragPos);
    float theta = dot(lightVec, normalize(-lightDir));

    float epsilon = cutOff - outerCutOff;
    float intensity = clamp((theta - outerCutOff) / epsilon, 0.0, 1.0);
    intensity *= 2.0;  
    intensity = clamp(intensity, 0.0, 1.0);

    vec3 ambient = 0.1 * lightColor * texColor;
    float diff = max(dot(norm, lightVec), 0.0);
    vec3 diffuse = diff * lightColor * texColor * (1.0 - metallic);

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightVec, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = spec * lightColor * mix(vec3(0.04), vec3(1.0), metallic)*1.5;

    vec3 reflectedColor = reflection * metallic;

    vec3 emissive = texColor * lightColor * 0.2;
    vec3 finalColor = ambient + intensity * (diffuse + specular) + reflectedColor + emissive;


    FragColor = vec4(finalColor, 1.0);
}

