#pragma once

#define GLM_ENABLE_EXPERIMENTAL

#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <sstream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm.hpp>

class Shaders {
public:

    // For reading shaders
    static std::string readShaderFile(const std::string& filepath) {
        std::ifstream stream(filepath);
        std::string line;
        std::stringstream ss;

        while (getline(stream, line)) {
            ss << line << "\n";
        }
        return ss.str();
    }

    // Function to compile a shader (works for both VERT and FRAG)
    // Parameters: type refers to GL_VERTEX_SHADER or GL_FRAGMENT_SHADER, source is the source code string
    static unsigned int CompileShader(unsigned int type, const std::string& source) {
        // Create the shader
        unsigned int id = glCreateShader(type);
        // Convert the source code into readable characters
        const char* src = source.c_str();
        // Compile the shader and check if it had any issues
        glShaderSource(id, 1, &src, nullptr);
        glCompileShader(id);
        int result;
        glGetShaderiv(id, GL_COMPILE_STATUS, &result);
        if (result == GL_FALSE) {
            int length;
            glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
            char* message = (char*)alloca(length * sizeof(char));
            glGetShaderInfoLog(id, length, &length, message);
            std::cout << "Failed to compile " << ((type == GL_VERTEX_SHADER) ? "Vertex Shader" : "Fragment Shader") << std::endl;
            std::cout << message << std::endl;
            glDeleteShader(id);
            return 0;
        }
        return id;
    }

    // Function to check for a compilation error
    static void checkForCompileTimeError(unsigned int shaderObj) {

        int success;
        glGetShaderiv(shaderObj, GL_COMPILE_STATUS, &success);
        if (success == GL_FALSE) {
            char message[1024];
            glGetShaderInfoLog(shaderObj, sizeof(message), NULL, message);
            std::cout << "Failed to compile Shader" << std::endl;
            std::cout << message << std::endl;
            glDeleteShader(shaderObj);
        }
    }

    // Function to create a program given the shaders
    static unsigned int CreateProgram(const std::string& vertexShader, const std::string& fragmentShader) {
        // Create the program
        unsigned int program = glCreateProgram();
        // Compile each shader and check for errors
        unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexShader);
        checkForCompileTimeError(vs);
        unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentShader);
        checkForCompileTimeError(fs);
        // Attach the shaders to the program
        glAttachShader(program, vs);
        glAttachShader(program, fs);
        // Link and validate our program
        glLinkProgram(program);
        glValidateProgram(program);
        // We don't need these copies of the shaders anymore
        glDeleteShader(vs);
        glDeleteShader(fs);
        // Return the final program
        return program;
    }

    static void SetMaterial(unsigned int program, glm::vec3 diffuse, glm::vec3 specular, float shininess, float k_d) {
        // Diffuse
        glUniform3fv(
            glGetUniformLocation(program, "material.diffuse"),
            1,
            glm::value_ptr(diffuse)
        );
        // Specular
        glUniform3fv(
            glGetUniformLocation(program, "material.specular"),
            1,
            glm::value_ptr(specular)
        );
        // Shininess
        glUniform1f(
            glGetUniformLocation(program, "material.shininess"),
            shininess
        );
        // k_d
        glUniform1f(
            glGetUniformLocation(program, "material.k_d"),
            k_d
        );
        //FOR TEXTURES:
        /*
        glUniform1f(
            glGetUniformLocation(program, "material.diffuse",
            0
        );
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuseMap)

        glUniform1f(
            glGetUniformLocation(program, "material.specular",
            1
        );
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specularMap)
        */
    }

    static void SetDirectionalLight(
        unsigned int program,
        glm::vec3 direction,
        glm::vec3 color,
        float intensity) {
        // Direction
        glUniform3fv(
            glGetUniformLocation(program, "dirLight.direction"),
            1,
            glm::value_ptr(direction)
        );
        // Ambient
        glUniform3fv(
            glGetUniformLocation(program, "dirLight.color"),
            1,
            glm::value_ptr(color)
        );
        // Intensity
        glUniform1f(
            glGetUniformLocation(program, "dirLight.intensity"),
            intensity
        );
    }

    static void SetPointLight(
        unsigned int program,
        glm::vec3 position,
        glm::vec3 color,
        float intensity) {
        // Position
        glUniform3fv(
            glGetUniformLocation(program, "pointLight.position"),
            1,
            glm::value_ptr(position)
        );
        // Color
        glUniform3fv(
            glGetUniformLocation(program, "pointLight.color"),
            1,
            glm::value_ptr(color)
        );
        // Intensity
        glUniform1f(
            glGetUniformLocation(program, "pointLight.intensity"),
            intensity
        );
    }

    static void SetLight(
        unsigned int program,
        glm::vec4 position,
        glm::vec3 color,
        float intensity
    ) {
        // Position
        glUniform4fv(
            glGetUniformLocation(program, "light.position"),
            1,
            glm::value_ptr(position)
        );
        // Color
        glUniform3fv(
            glGetUniformLocation(program, "light.color"),
            1,
            glm::value_ptr(color)
        );
        // Intensity
        glUniform1f(
            glGetUniformLocation(program, "light.intensity"),
            intensity
        );
    }

    //static void SetPointLight(
    //    unsigned int program, 
    //    int index,
    //    glm::vec3 position,
    //    glm::vec3 ambient, 
    //    glm::vec3 diffuse, 
    //    glm::vec3 specular, 
    //    float constant, 
    //    float linear, 
    //    float quadratic) {
    //    // Position
    //    glUniform3fv(
    //        glGetUniformLocation(program, ("pointLights[" + std::to_string(index) + "].position").c_str()),
    //        1,
    //        glm::value_ptr(position)
    //    );
    //    // Ambient
    //    glUniform3fv(
    //        glGetUniformLocation(program, ("pointLights[" + std::to_string(index) + "].ambient").c_str()),
    //        1,
    //        glm::value_ptr(ambient)
    //    );
    //    // Diffuse
    //    glUniform3fv(
    //        glGetUniformLocation(program, ("pointLights[" + std::to_string(index) + "].diffuse").c_str()),
    //        1,
    //        glm::value_ptr(diffuse)
    //    );
    //    // Specular
    //    glUniform3fv(
    //        glGetUniformLocation(program, ("pointLights[" + std::to_string(index) + "].specular").c_str()),
    //        1,
    //        glm::value_ptr(specular)
    //    );
    //    // Constant term
    //    glUniform1f(
    //        glGetUniformLocation(program, ("pointLights[" + std::to_string(index) + "].constant").c_str()),
    //        constant
    //    );
    //    // Linear term
    //    glUniform1f(
    //        glGetUniformLocation(program, ("pointLights[" + std::to_string(index) + "].linear").c_str()),
    //        linear
    //    );
    //    // Quadratic term
    //    glUniform1f(
    //        glGetUniformLocation(program, ("pointLights[" + std::to_string(index) + "].quadratic").c_str()),
    //        quadratic
    //    );
    //}
};