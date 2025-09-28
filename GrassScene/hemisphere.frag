#version 330 core

in vec3 Normal;

uniform vec3 materialColor;
uniform vec3 up;
uniform vec3 viewPos;
uniform vec3 groundLight;
uniform vec3 skyLight;
uniform samplerCube skybox;

out vec4 FragColor;

void main(){
	vec3 R = skyLight * materialColor;
	FragColor = vec4(texture(skybox, R).rgb, 1.0);
}