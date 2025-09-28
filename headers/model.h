#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <functional>

#include "tiny_obj_loader.h"

struct Vertex 
{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};

struct Material 
{
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;

    std::string diffuseTexPath;
    std::string emissionTexPath;
    GLuint diffuseTexID = 0;
    GLuint emissionTexID = 0;
};

class Model 
{
public:
    Model(const std::string& path);
    void Draw(unsigned int shaderID);
    void Draw_Water(std::function<void(const std::string& name, const Material& mat)> applyMaterialShader);
    std::vector<Material> materials;

private:
    struct Mesh 
    {
        std::vector<Vertex> vertices;
        GLuint VAO, VBO;
        int materialID;
    };

    std::vector<Mesh> meshes;
    std::vector<std::string> materialNames;
    
    void loadModel(const std::string& path);
    void setupMesh(Mesh& mesh);
};