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

class Camera {
public:
    // Camera position
    glm::vec3 Position;
    // Up vector
    glm::vec3 Up;
    // Constructor
    Camera(glm::vec3 position, glm::vec3 up) {
        Position = position;
        Up = up;
    }
    // Camera view matrix
    glm::mat4 GetViewMatrix(glm::vec3 lookAtPos) {
        return glm::lookAt(Position, lookAtPos, Up);
    }
    // Update position
    void UpdatePosition(float x, float y, float z) {
        Position = glm::vec3(x, y, z);
    }
};