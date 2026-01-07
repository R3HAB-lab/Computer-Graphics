#version 400 core

// Structure for matrices
uniform struct Matrices
{
	mat4 projMatrix;
	mat4 modelViewMatrix; 
	mat3 normalMatrix;
} matrices;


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
	
	// However in this lab we're going to play with the vertex position before this transformation
	vec3 p = inPosition;
	float og_Y = p.y;
	if(p.y > 0.f){
		p.y += sin(p.y + t)/10.f;
		p.x += sin(p.x + t)/10.f;
		p.z += sin(p.z + t)/10.f;


		if(p.y <= 0.f){
			p.y = 0.f;
		}
	}

	gl_Position = matrices.projMatrix * matrices.modelViewMatrix * vec4(p, 1.0);

	
	fLevels = levels;

	vTexCoord = inCoord;
	
	n = normalize(matrices.normalMatrix * inNormal);
	eyeP = matrices.modelViewMatrix * vec4(inPosition, 1.0f);
} 
