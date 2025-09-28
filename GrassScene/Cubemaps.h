#pragma once

#define GLM_ENABLE_EXPERIMENTAL
//#define STB_IMAGE_IMPLEMENTATION

#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm.hpp>
#include <gtc/type_ptr.hpp> // value_ptr
#include <gtx/string_cast.hpp>
//#include "stb_image.h"

class Cubemaps {
public:
	// Create and bind the textures
	static unsigned int CreateCubemap(std::vector<std::string> faces) {
		// Gen texture and bind
		unsigned int id;
		glGenTextures(1, &id);
		glBindTexture(GL_TEXTURE_CUBE_MAP, id);
		// Load in the images
		int w, h, channels;
		unsigned char* data;
		for (unsigned int i = 0; i < faces.size(); i++) {
			data = stbi_load(faces[i].c_str(), &w, &h, &channels, 0);
			if (data) {
				glTexImage2D(
					GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
					0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, data
				);
			}
			else {
				std::cout << "Cubemap failed to load at " << faces[i] << '\n';
			}
			stbi_image_free(data);
		}
		// Set wrapping and filtering methods
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
		// Send back the texture id
		return id;
	}
};