// Model.cpp (чтение .mtl и присвоение материалов)

#include "../headers/model.h"
#include "../headers/texture_load.h"

Model::Model(const std::string& path) 
{
    loadModel(path);
}

void Model::loadModel(const std::string& path) 
{
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> tinyMaterials;
    std::string warn, err;
    std::string baseDir = path.substr(0, path.find_last_of("/\\") + 1);

    if (!tinyobj::LoadObj(&attrib, &shapes, &tinyMaterials, &warn, &err, path.c_str(), baseDir.c_str())) 
    {
        throw std::runtime_error(warn + err);
    }
    std::cout << "Total meshes in model: " << shapes.size() << std::endl;

    
    for (const auto& mat : tinyMaterials) 
    {
        materialNames.push_back(mat.name);
        Material material;
        material.ambient = glm::vec3(mat.ambient[0], mat.ambient[1], mat.ambient[2]);
        material.diffuse = glm::vec3(mat.diffuse[0], mat.diffuse[1], mat.diffuse[2]);
        material.specular = glm::vec3(mat.specular[0], mat.specular[1], mat.specular[2]);
        material.shininess = mat.shininess;

        auto getFilename = [](const std::string& fullPath) -> std::string  
        {
            size_t lastSlash = fullPath.find_last_of("/\\");
            return (lastSlash != std::string::npos) ? fullPath.substr(lastSlash + 1) : fullPath;
        };

        material.diffuseTexPath = baseDir + getFilename(mat.diffuse_texname);
        material.emissionTexPath = baseDir + getFilename(mat.emissive_texname);

        material.diffuseTexID = loadTexture(material.diffuseTexPath.c_str());
        if (!mat.emissive_texname.empty())
            material.emissionTexID = loadTexture(material.emissionTexPath.c_str());

        materials.push_back(material);
    }

    for (const auto& shape : shapes) 
    {
        Mesh mesh;
        mesh.materialID = shape.mesh.material_ids.empty() ? 0 : shape.mesh.material_ids[0];

        // Вывод информации о текущем меше
        std::cout << "\nProcessing mesh '" << shape.name << "'" << std::endl;
        std::cout << "  - Material ID: " << mesh.materialID << std::endl;
        std::cout << "  - Indices count: " << shape.mesh.indices.size() << std::endl;

        for (const auto& index : shape.mesh.indices) 
        {
            Vertex vertex;
            vertex.position = glm::vec3(
                attrib.vertices[3 * index.vertex_index + 0],
                attrib.vertices[3 * index.vertex_index + 1],
                attrib.vertices[3 * index.vertex_index + 2]
            );
            if (index.normal_index >= 0) 
            {
                vertex.normal = glm::vec3(
                    attrib.normals[3 * index.normal_index + 0],
                    attrib.normals[3 * index.normal_index + 1],
                    attrib.normals[3 * index.normal_index + 2]
                );
            }
            else vertex.normal = glm::vec3(0);

            if (index.texcoord_index >= 0) 
            {
                vertex.texCoord = glm::vec2(
                    attrib.texcoords[2 * index.texcoord_index + 0],
                    1.0f - attrib.texcoords[2 * index.texcoord_index + 1]
                );
            }
            else vertex.texCoord = glm::vec2(0);

            mesh.vertices.push_back(vertex);
        }
        setupMesh(mesh);
        meshes.push_back(mesh);
    }
}

void Model::setupMesh(Mesh& mesh) 
{
    glGenVertexArrays(1, &mesh.VAO);
    glGenBuffers(1, &mesh.VBO);

    glBindVertexArray(mesh.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(Vertex), mesh.vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}


// функция отрисовки модели (Model.cpp)
void Model::Draw(unsigned int shaderID) 
{
    for (const auto& mesh : meshes)
    {
        const Material& mat = materials[mesh.materialID];
        glUniform3fv(glGetUniformLocation(shaderID, "material.ambient"), 1, glm::value_ptr(mat.ambient));
        glUniform3fv(glGetUniformLocation(shaderID, "material.diffuse"), 1, glm::value_ptr(mat.diffuse));
        glUniform3fv(glGetUniformLocation(shaderID, "material.specular"), 1, glm::value_ptr(mat.specular));
        glUniform1f(glGetUniformLocation(shaderID, "material.shininess"), mat.shininess);

        if (mat.diffuseTexID) 
        {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, mat.diffuseTexID);
            glUniform1i(glGetUniformLocation(shaderID, "diffuseMap"), 0);
        }
        if (mat.emissionTexID) 
        {
            glActiveTexture(GL_TEXTURE1);
            glBindTexture(GL_TEXTURE_2D, mat.emissionTexID);
            glUniform1i(glGetUniformLocation(shaderID, "emissionMap"), 1);
        }

        glBindVertexArray(mesh.VAO);
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(mesh.vertices.size()));
        glBindVertexArray(0);
    }
}

void Model::Draw_Water(std::function<void(const std::string& name, const Material& mat)> applyMaterialShader)
{
    for (size_t i = 0; i < meshes.size(); ++i) {
        const auto& mesh = meshes[i];
        const Material& mat = materials[mesh.materialID];
        const std::string& name = materialNames[mesh.materialID];

        applyMaterialShader(name, mat);

        glBindVertexArray(mesh.VAO);
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(mesh.vertices.size()));
        glBindVertexArray(0);
    }
}