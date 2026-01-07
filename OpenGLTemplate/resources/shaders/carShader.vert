#version 400 core

// Structure for matrices
uniform struct Matrices
{
	mat4 projMatrix;
	mat4 modelViewMatrix; 
	mat3 normalMatrix;
} matrices;


struct LightInfo
{
	vec4 position;
	vec3 La;
	vec3 Ld;
	vec3 Ls;
};

struct MaterialInfo
{
	vec3 Ma;
	vec3 Md;
	vec3 Ms;
	float shininess;
};

uniform LightInfo light1; 
uniform MaterialInfo material1; 

// Layout of vertex attributes in VBO
layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec2 inCoord;
layout (location = 2) in vec3 inNormal;

out vec2 vTexCoord;	// Texture coordinate

uniform float t;
uniform int levels;
out float fLevels;
out vec4 eyeP;
out vec3 n;

void main()
{	

	// Normally, one would simply transform the vertex spatial position using 
	// gl_Position = matrices.projMatrix * matrices.modelViewMatrix * vec4(inPosition, 1.0);
	
	// However in this lab we're going to play with the vertex position before this transformation
	vec3 p = inPosition;
	float og_Y = p.y;
	if(p.y > 0.05f){
		p.y += sin(p.y + t)/60.f; 
		//p.z += sin(p.z + t)/10.f;

		if(og_Y >= 0.05f && og_Y <= 0.2f && p.y < og_Y){
			p.y = og_Y;
			if(p.x > 0.15){
				p.x -= sin(p.x + t)/200.f;
			}
			if(p.x < 0.15){
				p.x += sin(p.x + t)/200.f;
			}
			
		}
		if(p.y <= 0.05f){
			p.y = 0.05f;
		}
	}

	gl_Position = matrices.projMatrix * matrices.modelViewMatrix * vec4(p, 1.0);

	
	fLevels = levels;

	vTexCoord = inCoord;
	
	n = normalize(matrices.normalMatrix * inNormal);
	eyeP = matrices.modelViewMatrix * vec4(inPosition, 1.0f);
} 
