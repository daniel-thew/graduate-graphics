#version 330 core

layout (location = 0) in vec3 position;
uniform vec3 color;
uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

out vec4 Color;

void main(){
	// Vertex position
	gl_Position = projection * view * model * vec4(position, 1);
	Color = vec4(color, 1.0);
}