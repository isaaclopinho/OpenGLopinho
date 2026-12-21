#version 400

in vec3 position;
out vec3 textureCoords;

uniform mat4 projectionMatrix;
uniform mat4 viewMatrix;

void main(void){
	
	// z = w: the sky sits at the far plane, behind everything, whatever the cube size
	vec4 clip = projectionMatrix * viewMatrix * vec4(position, 1.0);
	gl_Position = clip.xyww;
	textureCoords = position;
	
}