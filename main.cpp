#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

#include "shaders/shader.h"
#include "headers/camera.h"
#include "headers/model.h"
#include "headers/skybox.h"
#include "headers/texture_load.h"
#include "headers/shadow_mapping.h"


void framebuffer_size_callback(GLFWwindow* window, int width, int height);

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Michael Myers is following you", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_input);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    setupSkybox();

    Shader depthShader("shaders/depth.vs", "shaders/depth.fs");
    Shader skyboxShader("shaders/skybox.vs", "shaders/skybox.fs");
    Shader treeShader("shaders/tree.vs", "shaders/tree.fs");
    Shader knifeShader("shaders/knife.vs", "shaders/knife.fs");
    Shader michaelShader("shaders/michael.vs", "shaders/michael.fs");
    Shader glassShader("shaders/glass.vs", "shaders/glass.fs");
    Shader hookShader("shaders/tree.vs", "shaders/tree.fs");


    Model tree("models/tree.obj");
    Model knife("models/knife.obj");
    Model michael("models/michael.obj");
    Model glass("models/glass.obj");
    Model hook("models/hook.obj");


    std::vector<std::string> faces =
    {
        "textures/skybox/right.jpg",
        "textures/skybox/left.jpg",
        "textures/skybox/top.jpg",
        "textures/skybox/bottom.jpg",
        "textures/skybox/front.jpg",
        "textures/skybox/back.jpg"
    };

    unsigned int cubemapTexture = loadCubemap(faces);

    shadow_mapping_init();

    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cerr << "Framebuffer not complete!" << std::endl;

    while (!glfwWindowShouldClose(window))
    {
        float current_frame = glfwGetTime();
        delta_time = current_frame - last_frame;
        last_frame = current_frame;

        key_input(window, delta_time);

        glClearColor(0.8f, 0.9f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 treeModel, knifeModel, michaelModel, glassModel, hookModel;

        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
        glClear(GL_DEPTH_BUFFER_BIT);

        glm::vec3 lightPos(-0.5f, 1.77f, -0.3f);
        glm::mat4 lightProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, 1.0f, 20.0f);
        glm::mat4 lightView = glm::lookAt(lightPos, lightPos + glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 lightSpaceMatrix = lightProjection * lightView;

        depthShader.use();
        depthShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);

        treeModel = glm::mat4(1.0f);
        treeModel = glm::translate(treeModel, glm::vec3(-4.0f, -5.0f, -5.0f));
        treeModel = glm::scale(treeModel, glm::vec3(0.03f));
        depthShader.setMat4("model", treeModel);
        tree.Draw(depthShader.ID);

        knifeModel = glm::mat4(1.0f);
        knifeModel = glm::translate(knifeModel, glm::vec3(1.4f, -1.40f, -7.00f));
        knifeModel = glm::rotate(knifeModel, glm::radians(-70.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        knifeModel = glm::scale(knifeModel, glm::vec3(4.0f));
        depthShader.setMat4("model", knifeModel);
        knife.Draw(depthShader.ID);

        michaelModel = glm::mat4(1.0f);
        michaelModel = glm::translate(michaelModel, glm::vec3(0.0f, -5.0f, -7.0f));
        michaelModel = glm::scale(michaelModel, glm::vec3(0.05f));
        michaelModel = glm::rotate(michaelModel, glm::radians(35.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        depthShader.setMat4("model", michaelModel);
        michael.Draw(depthShader.ID);

        hookModel = glm::mat4(1.0f);
        hookModel = glm::translate(hookModel, glm::vec3(0.0f, 1.5f, -13.0f)); 
        hookModel = glm::scale(hookModel, glm::vec3(7.0f));
        depthShader.setMat4("model", hookModel);
        hook.Draw(depthShader.ID);

        glassModel = glm::mat4(1.0f);
        glassModel = glm::translate(glassModel, glm::vec3(0.4f, -2.40f, -1.2f));
        glassModel = glm::rotate(glassModel, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glassModel = glm::rotate(glassModel, glm::radians(-25.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        glassModel = glm::scale(glassModel, glm::vec3(2.0f));
        depthShader.setMat4("model", glassModel);
        glass.Draw(depthShader.ID); // Рендер только стекла в тенях

        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        glViewport(0, 0, WIDTH, HEIGHT);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // рендер skybox
        glDepthMask(GL_FALSE);

        skyboxShader.use();
        skyboxShader.setInt("skybox", 0);

        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glm::mat4 projection = glm::perspective(glm::radians(fov), (float)WIDTH / HEIGHT, 0.1f, 100.0f);

        skyboxShader.setMat4("view", view);
        skyboxShader.setMat4("projection", projection);

        glBindVertexArray(skyboxVAO);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture); 
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);

        glDepthMask(GL_TRUE);

        // Дерево
        treeShader.use();
        treeShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        treeShader.setInt("shadowMap", 1);
        treeShader.setMat4("projection", projection);
        treeShader.setMat4("view", view);
        treeShader.setMat4("model", treeModel);
        treeShader.setVec3("viewPos", cameraPos);
        treeShader.setVec3("lightPos", glm::vec3(-0.6f, 1.2f, -0.3f));
        treeShader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 0.95f));
        treeShader.setInt("diffuseMap", 0);
        tree.Draw(treeShader.ID);

        // Ножик
        knifeShader.use();
        knifeShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        knifeShader.setInt("shadowMap", 1);
        knifeShader.setMat4("projection", projection);
        knifeShader.setMat4("view", view);
        knifeShader.setMat4("model", knifeModel);
        knifeShader.setVec3("viewPos", cameraPos);
        knifeShader.setVec3("lightPos", glm::vec3(-0.5f, 1.77f, -0.3f));
        knifeShader.setVec3("lightDir", glm::vec3(0.0f, -1.0f, 0.0f));
        knifeShader.setFloat("cutOff", glm::cos(glm::radians(12.5f)));
        knifeShader.setFloat("outerCutOff", glm::cos(glm::radians(17.5f)));
        knifeShader.setVec3("lightColor", glm::vec3(3.0f, 3.0f, 2.85f));
        knifeShader.setFloat("metallic", 1.0f);
        knifeShader.setInt("diffuseMap", 0);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
        knifeShader.setInt("skybox", 1);

        knife.Draw(knifeShader.ID);

        // Майкл Майерс
        /*michaelShader.use();
        michaelShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        michaelShader.setInt("shadowMap", 1);
        michaelShader.setMat4("projection", projection);
        michaelShader.setMat4("view", view);
        michaelShader.setMat4("model", michaelModel);
        michaelShader.setVec3("viewPos", cameraPos);
        michael.Draw(michaelShader.ID);*/

        michaelShader.use();
        michaelShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        michaelShader.setInt("shadowMap", 1);
        michaelShader.setMat4("projection", projection);
        michaelShader.setMat4("view", view);
        michaelShader.setMat4("model", michaelModel);
        michaelShader.setVec3("viewPos", cameraPos);
        michaelShader.setVec3("lightPos", glm::vec3(-0.6f, 1.2f, -0.3f)); // Убедитесь, что lightPos совпадает с tree
        michaelShader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 0.95f)); // Совпадает с tree
        michaelShader.setInt("diffuseMap", 0);
        // Настройка material
        michaelShader.setVec3("material.ambient", glm::vec3(0.2f, 0.2f, 0.2f)); // Пример значений
        michaelShader.setVec3("material.diffuse", glm::vec3(0.8f, 0.8f, 0.8f)); // Пример значений
        michaelShader.setFloat("material.shininess", 32.0f); // Не используется, но задано для совместимости
        michael.Draw(michaelShader.ID);

        // Крюк 
        hookShader.use();
        hookShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        hookShader.setInt("shadowMap", 1);
        hookShader.setMat4("projection", projection);
        hookShader.setMat4("view", view);
        hookShader.setMat4("model", hookModel);
        hookShader.setVec3("viewPos", cameraPos);
        hookShader.setVec3("lightPos", glm::vec3(-0.6f, 1.2f, -0.3f));
        hookShader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 0.95f));
        hookShader.setInt("diffuseMap", 0);
        hook.Draw(hookShader.ID);



        // Стекло
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE); 

        glassShader.use();
        glassShader.setMat4("projection", projection);
        glassShader.setMat4("view", view);
        glassShader.setMat4("model", glassModel);
        glassShader.setVec3("cameraPos", cameraPos);
        glassShader.setFloat("refractionIndex", 1.5f);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
        glEnable(GL_BLEND);

        glass.Draw(glassShader.ID); 

        glDepthMask(GL_TRUE); 
        glDisable(GL_BLEND); 

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}