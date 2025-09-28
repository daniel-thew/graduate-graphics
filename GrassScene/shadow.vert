#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform vec3 Norm;
uniform vec3 Known;
uniform vec3 Light;

void main(){
	vec3 P = (model * vec4(aPos, 1.0)).xyz;
	vec3 Pprime = P + (dot(Norm, (Known - P)) / dot(Norm, (P - Light))) * (P - Light);
	gl_Position = projection * view * vec4(Pprime, 1.0);
}