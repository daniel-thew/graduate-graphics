#pragma once

/*
NOTES:
This runs with x64
*/

#define GLM_ENABLE_EXPERIMENTAL
//#define STB_IMAGE_IMPLEMENTATION

#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <sstream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm.hpp>
#include <gtc/type_ptr.hpp> // value_ptr
#include <gtx/string_cast.hpp>

#include "OBJ_Loader.h"
#include "Assignment6Specs.h"
//#include "stb_image.h"

#include "Assimp.h"

class Setup {
public:


    // Bounding box, with a center and...bounds. And diameter.
    struct Bounds {
        glm::vec3 center, min, max;
        float dia;
    };

    // Struct for the object model; holds VAOs, bounds, elements, and the number of meshes.
    struct Objects {
        int nMeshes;
        unsigned int* vaos;
        // Added so I can delete at the end.
        unsigned int* vbos;
        struct Setup::Bounds* bounds;
        unsigned int* nelements;
    };

    // Computing the bounding box.
    static Bounds computeBounds(const std::vector<Vertex>& V, int n) {
        // Bounds for each plane.
        float
            min_x, max_x,
            min_y, max_y,
            min_z, max_z;
        min_x = max_x = V[0].Position.x;
        min_y = max_y = V[0].Position.y;
        min_z = max_z = V[0].Position.z;
        // For each vertex, if there's a new min or max, update it.
        for (int i = 0; i < n; i++) {
            if (V[i].Position.x < min_x) min_x = V[i].Position.x;
            if (V[i].Position.x > max_x) max_x = V[i].Position.x;
            if (V[i].Position.y < min_y) min_y = V[i].Position.y;
            if (V[i].Position.y > max_y) max_y = V[i].Position.y;
            if (V[i].Position.z < min_z) min_z = V[i].Position.z;
            if (V[i].Position.z > max_z) max_z = V[i].Position.z;
        }
        // Apply these mins to the bounds as a vec3.
        Setup::Bounds bounds;
        bounds.min = glm::vec3(min_x, min_y, min_z);
        bounds.max = glm::vec3(max_x, max_y, max_z);
        // Print the bounds.
        std::cout << "Bounds = [" << glm::to_string(bounds.min) <<
            glm::to_string(bounds.max) << std::endl;
        // Establish the object's center.
        bounds.center = (bounds.min + bounds.max) / 2.f;
        // Establish the diameter.
        glm::vec3 diaVector = bounds.max - bounds.min;
        bounds.dia = glm::length(diaVector);
        // Print other data and return.
        std::cout << "radius: " << bounds.dia / 2 << std::endl;
        std::cout << "Center = " << glm::to_string(bounds.center) << std::endl;
        return bounds;
    }
    // Function to get the object.
    static Model read_obj_file(const std::string& objFilePath) {
        //objl::Loader* loader = new objl::Loader;
        //// Load .obj File
        //loader->LoadFile(objFilePath);
        //return loader->LoadedMeshes;
        return Model(objFilePath.c_str());
    }

    // Function to create vertex array objects for a number of object meshes.
    //static void create_VAOs(Objects& modelObject, std::vector<objl::Mesh>& loadedMeshes) {
    //    // Get the number of meshes.
    //    int nMeshes = loadedMeshes.size();
    //    std::cout << "Meshes #" << nMeshes << std::endl;
    //    // Apply blank variables (and nMeshes) to the model.
    //    modelObject.nMeshes = nMeshes;
    //    modelObject.vaos = new unsigned int[nMeshes];
    //    modelObject.vbos = new unsigned int[nMeshes];
    //    modelObject.nelements = new unsigned int[nMeshes];
    //    modelObject.bounds = new struct Setup::Bounds[nMeshes];
    //    int i = 0;
    //    // For each mesh in the meshes...
    //    for (const auto& _curMesh : loadedMeshes) {
    //        // Get the number of vertices from the mesh.
    //        int nVerts = _curMesh.Vertices.size();
    //        // Bytes per vertex.
    //        int nBytesPerVertex = sizeof(_curMesh.Vertices[0]);
    //        // Floating points per vertex.
    //        int nFloatsPerVertex = nBytesPerVertex / sizeof(float);
    //        // Array for the vertices.
    //        float* vertices = new float[nFloatsPerVertex * nVerts];
    //        // Number of elements.
    //        int nElements = _curMesh.Indices.size();
    //        // Assign nelements.
    //        modelObject.nelements[i] = nElements;
    //        // Print data.
    //        std::cout << "verts #" << nVerts << " size of floats per vertex: " <<
    //            nFloatsPerVertex << std::endl;
    //        std::cout << "elements #" << nElements << std::endl;
    //        // Set the bounds using computeBounds
    //        modelObject.bounds[i] = Setup::computeBounds(_curMesh.Vertices, nVerts);
    //        // Copy data from Vertices in the mesh to the vertices array.
    //        memcpy(vertices, _curMesh.Vertices.data(), nBytesPerVertex * nVerts);
    //        // Normal VAO and VBO shenanigans.
    //        unsigned int vao;
    //        glGenVertexArrays(1, &vao);
    //        glBindVertexArray(vao);
    //        modelObject.vaos[i] = vao;
    //        unsigned int vbo;
    //        glGenBuffers(1, &vbo);
    //        modelObject.vbos[i] = vbo;
    //        glBindBuffer(GL_ARRAY_BUFFER, vbo);
    //        glBufferData(GL_ARRAY_BUFFER, nBytesPerVertex * nVerts, vertices,
    //            GL_STATIC_DRAW);
    //        glEnableVertexAttribArray(0);
    //        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, nBytesPerVertex, 0);
    //        glEnableVertexAttribArray(1);
    //        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, nBytesPerVertex, (void*)(3 * sizeof(float)));
    //        // To enable Texture coordinate attributes uncomments the following lines.
    //        glEnableVertexAttribArray(2);
    //        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, nBytesPerVertex, (void*)(6 * sizeof(float)));
    //        glBindBuffer(GL_ARRAY_BUFFER, 0);
    //        glBindVertexArray(0);
    //        //Light shenanigans
    //        unsigned int light_vao;
    //        glGenVertexArrays(1, &light_vao);
    //        glBindVertexArray(light_vao);
    //        glBindBuffer(GL_ARRAY_BUFFER, vbo);
    //        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    //        glEnableVertexAttribArray(0);
    //        i++;
    //    }
    //}
    // utility function for loading a 2D texture from file
// ---------------------------------------------------
    unsigned int loadTexture(char const* path)
    {
        unsigned int textureID;
        glGenTextures(1, &textureID);

        int width, height, nrComponents;
        unsigned char* data = stbi_load(path, &width, &height, &nrComponents, 0);
        if (data)
        {
            GLenum format;
            if (nrComponents == 1)
                format = GL_RED;
            else if (nrComponents == 3)
                format = GL_RGB;
            else if (nrComponents == 4)
                format = GL_RGBA;

            glBindTexture(GL_TEXTURE_2D, textureID);
            glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            stbi_image_free(data);
        }
        else
        {
            std::cout << "Texture failed to load at path: " << path << std::endl;
            stbi_image_free(data);
        }

        return textureID;
    }
};