#pragma once

#define GLM_ENABLE_EXPERIMENTAL

#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <sstream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm.hpp>
#include <gtc/type_ptr.hpp> // value_ptr
#include <gtx/string_cast.hpp>

class Light {
public:
    // Camera position
    glm::vec4 Position;
    // Color
    glm::vec3 Color;
    // Intensity
    float Intensity;
    // Constructor
    Light(glm::vec4 position, glm::vec3 color, float intensity) {
        Position = position;
        Color = color;
        Intensity = intensity;
    }
    // Update position
    void UpdatePosition(float x, float y, float z) {
        Position = glm::vec4(x, y, z, Position.w);
    }
};