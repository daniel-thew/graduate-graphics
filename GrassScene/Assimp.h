#pragma once

#define GLM_ENABLE_EXPERIMENTAL
#define STB_IMAGE_IMPLEMENTATION

#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "stb_image.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm.hpp>
#include <gtc/type_ptr.hpp> // value_ptr
#include <gtx/string_cast.hpp>

// Vertex for object model
struct Vertex {
	// Vertex has a position, a normal vector, and texture coordinates
	glm::vec3 Position;
	glm::vec3 Normal;
	glm::vec2 TexCoords;
};

// Texture
struct Texture {
	// Texture has an ID and a type
	unsigned int id;
	std::string type;
	std::string path;
};

// Bounding box, with a center and...bounds. And diameter.
struct Bounds {
	glm::vec3 center, min, max;
	float dia;
};


// Get a texture from a file
unsigned int TextureFromFile(const char* path, const std::string& directory) {
	// Get the file name
	std::string filename = std::string(path);
	filename = directory + '/' + filename;
	// Get the texture ready
	unsigned int textureID;
	glGenTextures(1, &textureID);
	// Load in the data
	int width, height, numberComponents;
	unsigned char* data = stbi_load(filename.c_str(), &width, &height, &numberComponents, 0);
	// If we have data
	if (data) {
		// Depending on the number of components, set out coloring
		GLenum format;
		if (numberComponents == 1) format = GL_RED;
		else if (numberComponents == 3) format = GL_RGB;
		else if (numberComponents == 4) format = GL_RGBA;
		// Bind and get the texture image
		glBindTexture(GL_TEXTURE_2D, textureID);
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
		// Set texture parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		// Free data
		stbi_image_free(data);
	}
	// If we have no data
	else {
		// Say where the data ISN'T and free data
		std::cout << "Texture failed to load at path: " << path << std::endl;
		stbi_image_free(data);
	}
	// Return texture
	return textureID;
}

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
	Bounds bounds;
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

// Mesh class
class Mesh {
public:
	// Each mesh has a set of vertice, indices, and textures
	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
	std::vector<Texture> textures;
	Bounds bounds;

	// Obvious constructor
	Mesh(std::vector<Vertex> vertices,
		std::vector<unsigned int> indices,
		std::vector<Texture> textures
	) {
		this->vertices = vertices;
		this->indices = indices;
		this->textures = textures;
		// Set up the mesh
		setupMesh();
		this->bounds = computeBounds(vertices, vertices.size());
	}
	// Draw the mesh for thr given shader program
	void Draw(unsigned int program) {
		unsigned int diffuseNumber = 1;
		unsigned int specularNumber = 1;
		// For each texture
		for (unsigned int i = 0; i < textures.size(); i++) {
			// Using the current texture...
			glActiveTexture(GL_TEXTURE0 + i);
			// Strings for the number of the current texture and its name
			std::string number;
			std::string name = textures[i].type;
			// Apply thr proper index of the diffuse or specular texture
			if (name == "texture_diffuse") {
				number = std::to_string(diffuseNumber++);
			}
			else if (name == "texture_specular") {
				number = std::to_string(specularNumber++);
			}
			// Basically this function from the tutorial:
			//shader.setInt(("material." + name + number).c_str(), i);
			glUniform1f(
				glGetUniformLocation(program, ("material." + name + number).c_str()),
				i
			);
			// Bind the texture
			glBindTexture(GL_TEXTURE_2D, textures[i].id);
		}
		// Reset active texture
		glActiveTexture(GL_TEXTURE0);
		// Bind current VAO
		glBindVertexArray(vao);
		// Draw the mesh
		glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);
	}

	// Set up the mesh
	unsigned int vao, vbo, ebo;
	void setupMesh() {
		// Set up arrays/buffers
		glGenVertexArrays(1, &vao);
		glGenBuffers(1, &vbo);
		glGenBuffers(1, &ebo);
		// Bind currently relevant VAO
		glBindVertexArray(vao);
		// Set up VBO, bind vert data
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER,
			vertices.size() * sizeof(Vertex),
			&vertices[0],
			GL_STATIC_DRAW);
		// Set up EBO, bind index data
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER,
			indices.size() * sizeof(unsigned int),
			&indices[0],
			GL_STATIC_DRAW);
		// Make sure our VAO is enabled
		glEnableVertexAttribArray(0);
		// Make space for vertices
		glVertexAttribPointer(0,
			3,
			GL_FLOAT,
			GL_FALSE,
			sizeof(Vertex),
			(void*)0);
		// Make space for Normals
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1,
			3,
			GL_FLOAT,
			GL_FALSE,
			sizeof(Vertex),
			(void*)offsetof(Vertex, Normal));
		// Make space for TexCoords
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2,
			2,
			GL_FLOAT,
			GL_FALSE,
			sizeof(Vertex),
			(void*)offsetof(Vertex, TexCoords));
		// Reset
		glBindVertexArray(0);
	}
};

// Model class
class Model {
public:
	// The meshes in our model and its file directory
	std::vector<Mesh> meshes;
	std::string directory;
	// Constructor for a model at a given path
	Model(const char* path) {
		loadModel(path);
	}
	// Draw the model for a given shader program
	void Draw(unsigned int program) {
		// For each mesh in the model, draw it
		for (unsigned int i = 0; i < meshes.size(); i++) {
			meshes[i].Draw(program);
		}
	}
private:
	// Textures that have been loaded already
	std::vector<Texture> textures_loaded;
	// Load the model
	void loadModel(std::string path) {
		// Using Assimp, get our importer
		Assimp::Importer import;
		// This is our scene, using triangles and flipping the UVs (?)
		const aiScene *scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);
		// If we have no scene, it's incomplete, or we have no root node
		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
			// Throw error!
			std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
			return;
		}
		// Our last directory
		directory = path.substr(0, path.find_last_of('/'));
		// Process each node, goes to recursive loop
		processNode(scene->mRootNode, scene);
	}
	// Processing a node in the scene, starting at the root node
	void processNode(aiNode* node, const aiScene* scene) {
		// For each mesh in the node...
		for (unsigned int i = 0; i < node->mNumMeshes; i++) {
			// Add the mesh to the scene
			aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
			meshes.push_back(processMesh(mesh, scene));
		}
		// For each child node, redo the processing
		for (unsigned int i = 0; i < node->mNumChildren; i++) {
			processNode(node->mChildren[i], scene);
		}
	}
	// Translating an aiMesh to our mesh object
	Mesh processMesh(aiMesh* mesh, const aiScene* scene) {
		std::vector<Vertex> vertices;
		std::vector<unsigned int> indices;
		std::vector<Texture> textures;

		for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
			Vertex vertex;
			// Processing...
			glm::vec3 vector;
			// Vertices
			vector.x = mesh->mVertices[i].x;
			vector.y = mesh->mVertices[i].y;
			vector.z = mesh->mVertices[i].z;
			vertex.Position = vector;
			// Normals (we can keep reusing vector since we already applied
			// it to position
			if (mesh->mNormals) {
				vector.x = mesh->mNormals[i].x;
				vector.y = mesh->mNormals[i].y;
				vector.z = mesh->mNormals[i].z;
				vertex.Normal = vector;
			}
			// Texture coords
			// Be sure we have tex coords first
			if (mesh->mTextureCoords[0]) {
				// Auxiliary vector
				glm::vec2 vec;
				// Apply current texcoords x and y
				vec.x = mesh->mTextureCoords[0][i].x;
				vec.y = mesh->mTextureCoords[0][i].y;
				// Apply to vertex
				vertex.TexCoords = vec;
			}
			// If we don't have a texture, apply a nothing burger
			else {
				vertex.TexCoords = glm::vec2(0.0f, 0.0f);
			}
			// Add vertex to vector
			vertices.push_back(vertex);
		}
		// Processing indices...
		// Each face represents a single primitive
		for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
			aiFace face = mesh->mFaces[i];
			for (unsigned int j = 0; j < face.mNumIndices; j++) {
				indices.push_back(face.mIndices[j]);
			}
		}
		// Process material...
		if (mesh->mMaterialIndex >= 0) {
			// Get our current material
			aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
			// Load in our diffuse textures and add them to textures
			std::vector<Texture> diffuseMaps = loadMaterialTextures(material,
				aiTextureType_DIFFUSE, "texture_diffuse");
			textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
			// Load in our specular textures and add them to textures
			std::vector<Texture> specularMaps = loadMaterialTextures(material,
				aiTextureType_SPECULAR, "texture_specular");
			textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
		}
		// Return a new mesh
		return Mesh(vertices, indices, textures);
	}
	// Load the material texture
	std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName) {
		std::vector<Texture> textures;
		// For each texture
		for (unsigned int i = 0; i < mat->GetTextureCount(type); i++) {
			// Get the texture and apply the data, add to textures
			aiString str;
			mat->GetTexture(type, i, &str);
			// Skip bool in case we already loaded a texture
			bool skip = false;
			// For each texture loaded
			for (unsigned int j = 0; j < textures_loaded.size(); j++) {
				// If we've loaded this texture, add it to the loaded vec and skip
				if (std::strcmp(textures_loaded[i].path.data(), str.C_Str()) == 0) {
					textures.push_back(textures_loaded[j]);
					skip = true;
					break;
				}
			}
			// If we aren't skipping, add the texture info
			if (!skip) {
				Texture texture;
				texture.id = TextureFromFile(str.C_Str(), directory);
				texture.type = typeName;
				texture.path = str.C_Str();
				textures.push_back(texture);
				textures_loaded.push_back(texture);
			}
		}
		return textures;
	}
};