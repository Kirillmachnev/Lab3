#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <iostream>


unsigned int loadCubemap(std::vector<std::string> faces);
unsigned int loadTexture(const char* path);