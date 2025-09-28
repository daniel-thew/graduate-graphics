#pragma once

#define GLM_ENABLE_EXPERIMENTAL

#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <sstream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm.hpp>

class Instancing {
public:
	static void Instance(unsigned int current_vao) {
        // Using this VAO
        glBindVertexArray(current_vao);
        std::size_t vec4Size = sizeof(glm::vec4);
        // Using array 3
        glEnableVertexAttribArray(3);
        // Set a pointer here
        glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, 4 * vec4Size, (void*)0);
        // Repeat for a few more times
        glEnableVertexAttribArray(4);
        glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, 4 * vec4Size, (void*)(1 * vec4Size));
        glEnableVertexAttribArray(5);
        glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, 4 * vec4Size, (void*)(2 * vec4Size));
        glEnableVertexAttribArray(6);
        glVertexAttribPointer(6, 4, GL_FLOAT, GL_FALSE, 4 * vec4Size, (void*)(3 * vec4Size));
        glVertexAttribDivisor(3, 1); // The 2nd parameter value 1 indicates this attribute will be updated once per instance.
        glVertexAttribDivisor(4, 1); // All other vertices from a particular instance will receive a duplicate copy of these attributes.
        glVertexAttribDivisor(5, 1);
        glVertexAttribDivisor(6, 1);
        // Go back to start
        glBindVertexArray(0);
	}
};