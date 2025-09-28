#version 330 core

struct Material{
	//Replace this with ambient, diffuse, specular
	//sampler2D diffuse;
	//sampler2D specular
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;
	float k_d;
};

struct DirectionalLight{
	vec3 direction;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

struct PointLight{
	vec3 position;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;

	float constant;
	float linear;
	float quadratic;

	//For spotlight:
	//float cutOff;
	//float outerCutOff;
};

//Texture
//in vec2 TexCoords;

in vec3 Normal;
in vec3 fragPos;

out vec4 outColor;

uniform vec3 viewPos;
uniform Material material;
uniform DirectionalLight dirLight;
#define NR_POINT_LIGHTS 4
uniform PointLight pointLights[NR_POINT_LIGHTS];

vec3 CalculateDirectionalLight(DirectionalLight light, vec3 normal, vec3 viewDir){
	// Normalize inverted light direction
	vec3 lightDirection = normalize(-light.direction);
	
	// Calculate diffuse light
	float diffuse = max(dot(normal, lightDirection), 0.0);
	
	// Calculate ambient light
	//For textures:
	//vec3 ambient = light.ambient * vec3(texture(material.diffuse, TexCoords));
	vec3 ambientLight = light.ambient * material.ambient;

	// Calculate diffuse light
	//For textures:
	//vec3 diffuseLight = light.diffuse * diffuse * vec3(texture(material.diffuse, TexCoords));
	vec3 diffuseLight = light.diffuse * (diffuse * material.diffuse);

	// Calculate specular light
	//For textures:
	//vec3 specularLight = light.specular * specular * vec3(texture(material.specular, TexCoords));
	vec3 reflection = reflect(-lightDirection, normal);
	float specular = pow(max(dot(viewDir, reflection), 0.0), material.shininess);
	vec3 specularLight = light.specular * (specular * material.specular);
	
	return (ambientLight + (material.k_d * diffuseLight) + ((1 - material.k_d) * specularLight));
	// return (ambientLight + diffuseLight + specularLight);
}

vec3 CalculatePointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir){
	// Get light direction between points
	vec3 lightDirection = normalize(light.position - fragPos);
	
	//For attenuation:
	float distance = length(light.position - fragPos);
	float attenuation = 1.0 / (light.constant + light.linear * distance
	+ light.quadratic * (distance * distance));

	// Calculate ambient light
	//For textures:
	//vec3 ambient = light.ambient * vec3(texture(material.diffuse, TexCoords));
	vec3 ambientLight = light.ambient * material.ambient;

	// Calculate diffuse light
	//For textures:
	//vec3 diffuseLight = light.diffuse * diffuse * vec3(texture(material.diffuse, TexCoords));
	float diffuse = max(dot(normal, lightDirection), 0.0);
	vec3 diffuseLight = light.diffuse * (diffuse * material.diffuse);

	// Calculate specular light
	//For textures:
	//vec3 specularLight = light.specular * specular * vec3(texture(material.specular, TexCoords));
	vec3 reflection = reflect(-lightDirection, normal);
	float specular = pow(max(dot(viewDir, reflection), 0.0), material.shininess);
	vec3 specularLight = light.specular * (specular * material.specular);
	
	// Apply attenuation to smooth the light
	ambientLight *= attenuation;
	diffuseLight *= attenuation;
	specularLight *= attenuation;

	return (ambientLight + (material.k_d * diffuseLight) + ((1 - material.k_d) * specularLight));
	// return (ambientLight + diffuseLight + specularLight);
}

void main(){
	// Normalize the normal vector
	vec3 normal = normalize(Normal);

	// Get the view direction (from view position to frag position, as a vec3)
	vec3 viewDirection = normalize(viewPos - fragPos);

	// Get the light, startingwith directional and then adding point lights
	vec3 resultingLight = CalculateDirectionalLight(dirLight, normal, viewDirection);
	/*for (int i = 0; i < NR_POINT_LIGHTS; i++){
		resultingLight += CalculatePointLight(pointLights[i], normal, fragPos, viewDirection);
	}*/

	// Return light as a vec4
	outColor = vec4(resultingLight, 1.0);
}