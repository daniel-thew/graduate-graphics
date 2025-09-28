#pragma once

#include "Setup.h"

class Destroy {
public:
	static void endProgram(Setup::Objects modelObject, unsigned int program) {
        // Delete what we don't need anymore (vao, vbo, program) and terminate
        for (int i = 0; i < modelObject.nMeshes; i++) glDeleteVertexArrays(1, &modelObject.vaos[i]);
        for (int i = 0; i < modelObject.nMeshes; i++) glDeleteBuffers(1, &modelObject.vbos[i]);
        glDeleteProgram(program);
        glfwTerminate();
        std::cout << "Program terminated!";
	}
};