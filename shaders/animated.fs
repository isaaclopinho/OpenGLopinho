#version 330 core
out vec4 FragColor;

struct Material {
    sampler2D diffuse;
    sampler2D specular;    
    sampler2D emission;
    float shininess;
}; 

struct DirLight {
    vec3 direction;
  
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {    
    vec3 position;
    
    float constant;
    float linear;
    float quadratic;  
    float range; // past this distance the light adds nothing visible

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};  


struct SpotLight {
    vec3 position;
	vec3 direction;
	float cutOff;
	float outerCutOff;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

	float constant;
	float linear;
	float quadratic;
};

in vec3 FragPos;  
in vec3 Normal;  
in vec2 TexCoords;

uniform DirLight dirLight;
#define NR_POINT_LIGHTS 24
uniform PointLight pointLights[NR_POINT_LIGHTS];
uniform int numPointLights; // active lights, packed at the start of the array
uniform SpotLight light;
uniform int usingShadow;
uniform int receiveShadows; // 0 for characters: they cast shadows but are lit as before

uniform vec3 viewPos;
uniform Material material;
uniform sampler2D normalMap;
uniform sampler2DShadow shadowMap; // depth compared in hardware
uniform mat4 lightSpaceMatrix;

uniform float it;
uniform vec4 tint; // rgb mixed over the result by a
uniform vec4 fog; // rgb: colour, a: density (0: no fog)


vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir, vec3 albedo, vec3 specColor);
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 albedo, vec3 specColor);
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 getNormalFromMap();
float ShadowCalculation();

void main()
{      
 
   	vec3 norm = getNormalFromMap();
    	vec3 viewDir = normalize(viewPos - FragPos);

	vec3 albedo = texture(material.diffuse, TexCoords).rgb;
	vec3 specColor = texture(material.specular, TexCoords).rgb;

	vec3 result = CalcDirLight(dirLight, norm, viewDir, albedo, specColor);
	for(int i = 0; i < numPointLights; i++)
		result += CalcPointLight(pointLights[i], norm, FragPos, viewDir, albedo, specColor);

    	//result += CalcSpotLight(light, norm, FragPos, viewDir);    
    
	vec3 emission = texture(material.emission, TexCoords).rgb;

	result += emission;
	
	result = mix(result, tint.rgb, tint.a);
	float fogAmount = 1.0 - exp(-pow(length(viewPos - FragPos) * fog.a, 2.0));
	result = mix(result, fog.rgb, fogAmount);
	FragColor = vec4(result,1);
}

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir, vec3 albedo, vec3 specColor){

	vec3 lightDir = normalize(light.direction);
	float diff = max(dot(normal, lightDir), 0.0);
	vec3 reflectDir = reflect(-lightDir, normal);
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

	vec3 ambient = light.ambient * albedo;
	vec3 diffuse = light.diffuse * diff * albedo;
	vec3 specular = light.specular * spec * specColor;

	if(usingShadow == 1){
		// 'it' scales the sun's direct light in levels with shadows; in shadow only the
		// ambient light (and the specular highlight, as before) remains; the old formula,
		// (it - shadow), went negative. Lit areas look exactly as before.
		float lit = receiveShadows == 1 ? 1.0 - ShadowCalculation() : 1.0;
		return (ambient + it * lit * diff) * albedo + specular;
	}

	return ambient + diffuse + specular;
}

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 albedo, vec3 specColor){
	vec3 toLight = light.position - fragPos;
	float distance = length(toLight);
	if (distance > light.range)
		return vec3(0.0);
	vec3 lightDir = toLight / distance;

	float diff = max(dot(normal, lightDir), 0.0);
	vec3 reflectDir = reflect(-lightDir, normal);
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

	float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));

	return attenuation * ((light.ambient + light.diffuse * diff) * albedo + light.specular * spec * specColor);
}

vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir){
	vec3 lightDir = normalize(light.position.xyz - fragPos);
    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
    // specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // attenuation
    float distance = length(light.position.xyz - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    
    // spotlight intensity
    float theta = dot(lightDir, normalize(-light.direction)); 
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
    // combine results
    vec3 ambient = light.ambient * vec3(texture(material.diffuse, TexCoords));
    vec3 diffuse = light.diffuse * diff * vec3(texture(material.diffuse, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(material.specular, TexCoords));
    ambient *= attenuation * intensity;
    diffuse *= attenuation * intensity;
    specular *= attenuation * intensity;
    return (ambient + diffuse + specular);
}
vec3 getNormalFromMap()
{
    vec3 tangentNormal = texture(normalMap, TexCoords).xyz * 2.0 - 1.0;

    vec3 Q1  = dFdx(FragPos);
    vec3 Q2  = dFdy(FragPos);
    vec2 st1 = dFdx(TexCoords);
    vec2 st2 = dFdy(TexCoords);

    vec3 N   = normalize(Normal);
    vec3 T  = normalize(Q1*st2.t - Q2*st1.t);
    vec3 B  = -normalize(cross(N, T));
    mat3 TBN = mat3(T, B, N);

    return normalize(TBN * tangentNormal);
}

float ShadowCalculation(){
	// look up a point pushed slightly along the surface normal: removes acne on surfaces
	// at grazing angles without the large depth bias that detached shadows from objects
	vec3 n = normalize(Normal);
	float texelWorld = 2.0 / (length(vec3(lightSpaceMatrix[0][0], lightSpaceMatrix[1][0], lightSpaceMatrix[2][0])) * float(textureSize(shadowMap, 0).x));
	vec4 lightClip = lightSpaceMatrix * vec4(FragPos + n * texelWorld * 1.5, 1.0);
	vec3 projCoords = lightClip.xyz / lightClip.w;

	// outside the area the map covers: lit, with a soft fade at its border
	float edge = max(abs(projCoords.x), abs(projCoords.y));
	if (edge >= 1.0 || projCoords.z > 1.0)
		return 0.0;
	projCoords = projCoords * 0.5 + 0.5;

	vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));
	float lit = 0.0;
	for (int x = -1; x <= 1; ++x)
		for (int y = -1; y <= 1; ++y)
			lit += texture(shadowMap, vec3(projCoords.xy + vec2(x, y) * texelSize, projCoords.z));
	float shadow = 1.0 - lit / 9.0;

	return shadow * (1.0 - smoothstep(0.85, 1.0, edge));
}
