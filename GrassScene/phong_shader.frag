#version 330 core

struct Material{
	//Replace this with ambient, diffuse, specular
	//sampler2D diffuse;
	//sampler2D specular
	vec3 diffuse;
	vec3 specular;
	float shininess;
	float k_d;
};

struct DirectionalLight{
	vec3 direction;
	vec3 color;
	vec3 intensity;
};

struct PointLight{
	vec3 position;
	vec3 color;
	vec3 intensity;
};

struct Light{
	vec4 position;
	vec3 color;
	vec3 intensity;
};

//Texture
//in vec2 TexCoords;

in vec3 Normal;
in vec3 fragPos;

out vec4 outColor;

uniform vec3 viewPos;
uniform Material material;
uniform DirectionalLight dirLight;
uniform PointLight pointLight;
uniform Light light;

vec3 CalculateDirectionalLight(DirectionalLight light, vec3 normal, vec3 viewDir){
	vec3 Normal = normalize(light.direction);

	vec3 ambient_color = light.intensity * material.diffuse;

	vec3 diffuse = material.diffuse * clamp(dot(Normal, light.direction), 0, 1);
	vec3 diffuse_color = material.k_d * diffuse;

	vec3 specular = material.specular * pow(clamp(dot(Normal, Normal / 2.0), 0, 1), material.shininess);
	vec3 specular_color = (1 - material.k_d) * specular;

	return (ambient_color + diffuse_color + specular_color);
}

vec3 CalculatePointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir){
	vec3 Normal = normalize(light.position - fragPos);

	vec3 ambient_color = light.intensity * material.diffuse;

	vec3 diffuse = material.diffuse * clamp(dot(Normal, normal), 0, 1);
	vec3 diffuse_color = material.k_d * diffuse;
	
	vec3 reflection = reflect(-Normal, normal);
	vec3 specular = material.specular * pow(clamp(dot(viewDir, reflection), 0, 1), material.shininess);
	vec3 specular_color = (1 - material.k_d) * specular;

	return (ambient_color + diffuse_color + specular_color);
}

vec3 CalculateLight(Light light, vec3 normal, vec3 fragPos, vec3 viewDir){
	vec3 Normal;
	if (light.position.w == 0.0){
		Normal = normalize(-vec3(light.position));
	}
	else{
		Normal = normalize(vec3(light.position) - fragPos);
	}

	vec3 ambient_color = light.intensity * material.diffuse;

	vec3 diffuse = material.diffuse * clamp(dot(Normal, normal), 0, 1);
	vec3 diffuse_color = material.k_d * diffuse;

	vec3 reflection = reflect(-Normal, normal);
	vec3 specular = material.specular * pow(clamp(dot(viewDir, reflection), 0, 1), material.shininess);
	vec3 specular_color = (1 - material.k_d) * specular;

	return (ambient_color + diffuse_color + specular_color);
}

void main(){
	// outColor = vec4(CalculateDirectionalLight(dirLight, normalize(Normal), normalize(viewPos - fragPos)), 1.0);
	// outColor = vec4(CalculatePointLight(pointLight, normalize(Normal), fragPos, normalize(viewPos - fragPos)), 1.0);
	outColor = vec4(CalculateLight(light, normalize(Normal), fragPos, normalize(viewPos - fragPos)), 1.0);
}