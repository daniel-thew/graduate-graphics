#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
//For texture:
//layout (location = 2) in vec2 texture;
//layout (location = 3) in mat4 modelMatrix;
uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

out vec3 fragPos;
out vec3 Normal;
//For texture:
//out vec2 TexCoords;

void main(){
	// Vertex position
	gl_Position = projection * view * model * vec4(position, 1);
	// World space position for frag shader
	// Fragment position
	fragPos = vec3(model * vec4(position, 1.0));
	// Get the normal
	Normal = mat3(transpose(inverse(model))) * normal;
	//For textures:
	//TexCoords = texture;
}