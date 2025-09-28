/*
NOTES:
This runs with x64
*/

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

#include "Assimp.h"
#include "Shaders.h"
#include "Setup.h"
#include "Camera.h"
#include "Light.h"
#include "Instancing.h"
#include "Cubemaps.h"
#include "Destroy.h"

bool directional = false;

// Callback for exiting the graphics window
static void key_callback(GLFWwindow* window, int key, int keycode, int action, int mods) {
    // If the user presses the ESC key, the window should close
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    // If the user presses the L key, swap between point and directional light
    if (key == GLFW_KEY_L && action == GLFW_PRESS) {
        directional = !directional;
    }
}

// Main
int main()
{
    // Window width and height
    int width = 1280, height = 960;
    // If glfw fails to init, exit
    if (!glfwInit()) {
        std::cout << "GLFW failed to initialize!";
        return -1;
    }
    // Window! If it fails to create, exit glfw and exit. Otherwise, set the context and callback
    GLFWwindow* window = glfwCreateWindow(width, height, "Assignment 1", NULL, NULL);
    if (!window) {
        std::cout << "Window failed to create!";
        glfwTerminate();
        return -1;
    }
    // Need ti naje context current
    glfwMakeContextCurrent(window);
    // Set keys (ESC to...escape)
    glfwSetKeyCallback(window, key_callback);
    // Try to initiate glew and exit if failure
    GLenum err;
    if ((err = glewInit()) != GLEW_OK) {
        std::cout << "GLEW failed to initialize due to this error: " << glewGetErrorString(err) << std::endl;
        return -1;
    }
    // Some variables for maintaining framerate
    const double fpsLimit = 1.0 / 60.0;
    double lastFrameTime = 0;
    
    Model teapot = Setup::read_obj_file("objects/teapot.obj");
    //Model penguin = Setup::read_obj_file("objects/PenguinBaseMesh.obj");
    Model floor = Setup::read_obj_file("objects/bad_cube.obj");
    Model light_box = Setup::read_obj_file("objects/light_box.obj");
    std::vector<Model> models;
    models.push_back(teapot);
    //models.push_back(penguin);
    models.push_back(floor);
    models.push_back(light_box);

    // Setting up cubemaps
    float skyboxVertices[] = {
        // positions          
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };
    // Set up skybox vertex objects
    unsigned int skybox_vao, skybox_vbo;
    glGenVertexArrays(1, &skybox_vao);
    glGenBuffers(1, &skybox_vbo);
    glBindVertexArray(skybox_vao);
    glBindBuffer(GL_ARRAY_BUFFER, skybox_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    // Load the textures
    std::vector<std::string> skybox_faces = {
        "C:/Users/danie/OneDrive/Desktop/Fall 24 Classes/CompGraphWork/CAP5725/Park/posx.jpg",
        "C:/Users/danie/OneDrive/Desktop/Fall 24 Classes/CompGraphWork/CAP5725/Park/negx.jpg",
        "C:/Users/danie/OneDrive/Desktop/Fall 24 Classes/CompGraphWork/CAP5725/Park/posy.jpg",
        "C:/Users/danie/OneDrive/Desktop/Fall 24 Classes/CompGraphWork/CAP5725/Park/negy.jpg",
        "C:/Users/danie/OneDrive/Desktop/Fall 24 Classes/CompGraphWork/CAP5725/Park/posz.jpg",
        "C:/Users/danie/OneDrive/Desktop/Fall 24 Classes/CompGraphWork/CAP5725/Park/negz.jpg"
    };
    unsigned int skyboxTexture = Cubemaps::CreateCubemap(skybox_faces);

    // Set up vertex shader
    // We have to write the code in a GLchar (pointer) string
    /*std::string srcVS = Shaders::readShaderFile("shader.vert");
    std::string srcFS = Shaders::readShaderFile("phong_shader.frag");*/
    std::string srcVS = Shaders::readShaderFile("reflect.vert");
    std::string srcFS = Shaders::readShaderFile("reflect.frag");
    // Create shader program
    unsigned int program = Shaders::CreateProgram(srcVS, srcFS);
    glUseProgram(program);
    glUniform1i(
        glGetUniformLocation(program, "skybox"),
        0
    );
    // Set up vertex shader
    // We have to write the code in a GLchar (pointer) string
    srcVS = Shaders::readShaderFile("floor_shader.vert");
    srcFS = Shaders::readShaderFile("hemisphere.frag");
    // Create shader program
    unsigned int floor_program = Shaders::CreateProgram(srcVS, srcFS);
    glUseProgram(floor_program);
    glUniform1i(
        glGetUniformLocation(floor_program, "skybox"),
        0
    );
    // Set up vertex shader
    // We have to write the code in a GLchar (pointer) string
    srcVS = Shaders::readShaderFile("light_shader.vert");
    srcFS = Shaders::readShaderFile("light_shader.frag");
    // Create shader program
    unsigned int light_program = Shaders::CreateProgram(srcVS, srcFS);
    // Set up vertex shader
    // We have to write the code in a GLchar (pointer) string
    srcVS = Shaders::readShaderFile("cubemap.vert");
    srcFS = Shaders::readShaderFile("cubemap.frag");
    // Create shader program
    unsigned int cubemap_program = Shaders::CreateProgram(srcVS, srcFS);
    glUseProgram(cubemap_program);
    glUniform1i(
        glGetUniformLocation(cubemap_program, "skybox"),
        0
    );
    // Set up vertex shader
    // We have to write the code in a GLchar (pointer) string
    srcVS = Shaders::readShaderFile("shadow.vert");
    srcFS = Shaders::readShaderFile("shadow.frag");
    // Create shader program
    unsigned int shadow_program = Shaders::CreateProgram(srcVS, srcFS);

    // Variables for matrices, declared here so as not to redeclare in loop
    glm::mat4 translation_matrix;
    glm::mat4 scaling_matrix;
    glm::mat4 transformation_matrix;
    // Polygon mode for fill or lines
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    // Enable depth testing
    glEnable(GL_DEPTH_TEST);
    // Enable face culling
    //glEnable(GL_CULL_FACE);
    // Variables for projection matrix's perspective
    float fov = 45;
    float aspect = (float)width / (float)height;
    float near = 0.1, far = 100;

    // Variables for view matrix
    float radius = teapot.meshes[0].bounds.dia / 2.0;
    //float radius = penguin.meshes[0].bounds.dia / 2.0;
    float angle = glm::radians(45.0), rotation_angle = 0;
    float x, y, z;
    glm::vec3 up = glm::vec3(0, 1, 0);
    glm::vec3 eye_position, look_at_position;

    float distance = 25.0;
    Camera camera = Camera(glm::vec3(distance), glm::vec3(0, 1, 0));

    //LIGHTING
    //glm::vec3 lightDirection = glm::vec3(-0.2f, -1.0f, -0.3f);
    glm::vec3 lightDirection = glm::vec3(10.0f, 10.0f, 0.0f);
    float constant = 1.0f, linear = 0.09f, quadratic = 0.032f;
    // CAUTION:
    // THIS IS CURRENTLY HARD-CODED AS 4 IN THR FRAG SHADER
    int numPointLights = 4;
    glm::vec3 pointLightPositions[] = {
        glm::vec3(9.0f, 3.0f, -9.0f),
        glm::vec3(-9.0f, 3.0f, 9.0f),
        glm::vec3(9.0f, 3.0f, 9.0f),
        glm::vec3(-9.0f, 3.0f, -9.0f),
    };

    float light_distance = 15.0f;
    Light point_light = Light(glm::vec4(glm::vec3(light_distance), 1.0), glm::vec3(1.0), 0.05);
    Light dir_light = Light(glm::vec4(lightDirection, 0.0), glm::vec3(1.0), 0.05);
    Light light = dir_light;
    //TEXTURES
    /*
    unsigned int diffuseMap = Setup::loadTexture(FileSystem::getPath(diffusePath).c_str());
    unsigned int specularMap = Setup::loadTexture(FileSystem::getPath(specularPath).c_str());
    */

    // So long as the window hasn't been exited
    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        // So long as we meet our frame limit
        if ((now - lastFrameTime) >= fpsLimit) {
            // Clear the color buffer
            glClearColor(0.0, 0.0, 0.0, 0.0);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Update light location
            point_light.UpdatePosition(
                light_distance * cos(rotation_angle),
                light_distance * sin(angle),
                light_distance * sin(rotation_angle)
            );

            // Get our u/x, v/y, w/z coordinates for the camera
            // We're rotating around on the xz-plane, so each should be modified by one of the other
            /*camera.UpdatePosition(distance * cos(rotation_angle),
                distance * sin(angle),
                distance * sin(rotation_angle));*/


            // Looking at the ORIGIN now (Assignment 6)
            look_at_position = glm::vec3(0, 0, 0);
            // Get the projection matrix for the camera
            // perspective(fov in radians, aspect ratio, near plane, far plane)
            glm::mat4 projection_matrix = glm::perspective(glm::radians(fov), aspect, near, far);
            // Get the view matrix for the camera
            glm::mat4 view_matrix = camera.GetViewMatrix(look_at_position);

            light = point_light;

            // Make sure we specify our shader
            glUseProgram(program);
            // Translate the center back to the origin
            translation_matrix = glm::translate(glm::mat4(1.0f), -teapot.meshes[0].bounds.center);
            // Scale the object by 2.0
            scaling_matrix = glm::scale(glm::mat4(1.0f), glm::vec3(1.0f));
            // Transform the whole dang thing
            transformation_matrix = scaling_matrix * translation_matrix;
            // Move the object's center to the new locaton
            teapot.meshes[0].bounds.center = transformation_matrix * glm::vec4(teapot.meshes[0].bounds.center, 1.0);
            // Assign our uniform mat4 variables
            // Model matrix
            glUniformMatrix4fv(
                glGetUniformLocation(program, "model"),
                1, GL_FALSE,
                glm::value_ptr(transformation_matrix)
            );
            // Projection matrix
            glUniformMatrix4fv(
                glGetUniformLocation(program, "projection"),
                1, GL_FALSE,
                glm::value_ptr(projection_matrix)
            );
            // View matrix
            glUniformMatrix4fv(
                glGetUniformLocation(program, "view"),
                1, GL_FALSE,
                glm::value_ptr(view_matrix)
            );
            // View position
            glUniform3fv(
                glGetUniformLocation(program, "viewPos"),
                1,
                glm::value_ptr(camera.Position)
            );
            // Specify our VAO
            glBindVertexArray(teapot.meshes[0].vao);
            // Draw!
            glDrawArrays(GL_TRIANGLES, 0, teapot.meshes[0].vertices.size());


            glUseProgram(shadow_program);
            // Assign our uniform mat4 variables
            // Object model transformation matrix
            glUniformMatrix4fv(
                glGetUniformLocation(shadow_program, "model"),
                1, GL_FALSE,
                glm::value_ptr(transformation_matrix)
            );
            // Projection matrix
            glUniformMatrix4fv(
                glGetUniformLocation(shadow_program, "projection"),
                1, GL_FALSE,
                glm::value_ptr(projection_matrix)
            );
            // View matrix
            glUniformMatrix4fv(
                glGetUniformLocation(shadow_program, "view"),
                1, GL_FALSE,
                glm::value_ptr(view_matrix)
            );
            glUniform3fv(
                glGetUniformLocation(shadow_program, "Norm"),
                1,
                glm::value_ptr(glm::vec3(0.0f, 1.0f, 0.0f))
            );
            glUniform3fv(
                glGetUniformLocation(shadow_program, "Known"),
                1,
                glm::value_ptr(glm::vec3(0.0f))
                //glm::value_ptr(teapot.meshes[0].bounds.center)
            );
            glUniform3fv(
                glGetUniformLocation(shadow_program, "Light"),
                1,
                glm::value_ptr(glm::vec3(point_light.Position))
            );
            // Specify our VAO
            glBindVertexArray(teapot.meshes[0].vao);
            // Draw!
            glDrawArrays(GL_TRIANGLES, 0, teapot.meshes[0].vertices.size());
            glBindVertexArray(0);


            glUseProgram(floor_program);
            // Assignment 3
            // Translate the center back to the origin
            translation_matrix = glm::translate(glm::mat4(1.0f), -floor.meshes[0].bounds.center);
            // Unfortunately, the floor hasn't been translated to (0, 0, 0)
            // So we need to translate it down a little bit more so we can see the shadow
            translation_matrix = glm::translate(translation_matrix, glm::vec3(0, -1.06, 0));
            // Scale the object by 2.0
            scaling_matrix = glm::scale(glm::mat4(1.0f), glm::vec3(10, 0.05, 10));
            // Transform the whole dang thing
            transformation_matrix = scaling_matrix * translation_matrix;
            // Move the object's center to the new locaton
            floor.meshes[0].bounds.center = transformation_matrix * glm::vec4(floor.meshes[0].bounds.center, 1.0);

            // Assign our uniform mat4 variables
            // Object model transformation matrix
            glUniformMatrix4fv(
                glGetUniformLocation(floor_program, "model"),
                1, GL_FALSE,
                glm::value_ptr(transformation_matrix)
            );
            // Projection matrix
            glUniformMatrix4fv(
                glGetUniformLocation(floor_program, "projection"),
                1, GL_FALSE,
                glm::value_ptr(projection_matrix)
            );
            // View matrix
            glUniformMatrix4fv(
                glGetUniformLocation(floor_program, "view"),
                1, GL_FALSE,
                glm::value_ptr(view_matrix)
            );
            glUniform3fv(
                glGetUniformLocation(floor_program, "materialColor"),
                1,
                glm::value_ptr(glm::vec3(0, 1, 0))
            );
            glUniform3fv(
                glGetUniformLocation(floor_program, "up"),
                1,
                glm::value_ptr(glm::vec3(0, 1, 0))
            );
            glUniform3fv(
                glGetUniformLocation(floor_program, "viewPos"),
                1,
                glm::value_ptr(look_at_position)
            );
            glUniform3fv(
                glGetUniformLocation(floor_program, "groundLight"),
                1,
                glm::value_ptr(glm::vec3(0.32, 0.4, 0.11))
            );
            glUniform3fv(
                glGetUniformLocation(floor_program, "skyLight"),
                1,
                glm::value_ptr(glm::vec3(0.72, 0.74, 0.75))
            );
            


            //// Set floor material
            //Shaders::SetMaterial(
            //    floor_program,
            //    glm::vec3(0.0f, 0.6f, 0.0f),
            //    glm::vec3(1.0f),
            //    1.0f,
            //    1.0f
            //);
            //Shaders::SetLight(
            //    floor_program,
            //    light.Position,
            //    light.Color,
            //    light.Intensity
            //);
            glBindVertexArray(floor.meshes[0].vao);
            // Draw!
            //glDrawArrays(GL_TRIANGLES, 0, modelObject.nelements[1]);
            glDrawArrays(GL_TRIANGLES, 0, floor.meshes[0].vertices.size());
            glBindVertexArray(0);


            // Assignment 8
            // Change depth test so it passes when values are equal to depth buffer's content
            glDepthFunc(GL_LEQUAL);
            // Using skybox shader
            glUseProgram(cubemap_program);
            view_matrix = glm::mat4(glm::mat3(view_matrix));
            glUniformMatrix4fv(
                glGetUniformLocation(cubemap_program, "view"),
                1, GL_FALSE,
                glm::value_ptr(view_matrix)
            );
            glUniformMatrix4fv(
                glGetUniformLocation(cubemap_program, "projection"),
                1, GL_FALSE,
                glm::value_ptr(projection_matrix)
            );
            // Bind VAO
            glBindVertexArray(skybox_vao);
            // Activate texture
            glActiveTexture(GL_TEXTURE0);
            // Bind skybox texture
            glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTexture);
            // Draw skybox
            glDrawArrays(GL_TRIANGLES, 0, 36);
            // Reset vertex array
            glBindVertexArray(0);
            // Reset depth mask
            glDepthFunc(GL_LESS);

            // Increment our angle to rotate on xz-plane
            rotation_angle += 0.01;
            // Not necessary for now
            glUseProgram(0);
            // Swap the buffers
            glfwSwapBuffers(window);
            lastFrameTime = now;
        }
        // Check if any events (ESC key) occurred
        glfwPollEvents();
    }
    // Delete what we don't need anymore (vao, vbo, program) and terminate
    //Destroy::endProgram(modelObject, program);
    glDeleteProgram(program);
    glfwTerminate();
    std::cout << "Program terminated!";
    return 0;
}
