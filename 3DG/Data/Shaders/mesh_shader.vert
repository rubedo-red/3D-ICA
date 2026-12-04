#version 460 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNorm;
layout(location = 2) in vec2 aUV;
layout(location = 3) in vec3 aTangent;
layout(location = 4) in vec3 aBitangent;

out mat3 TBN;
out vec2 uv;
out vec3 world_pos;

uniform mat4 mesh_transform = mat4(1.f);
uniform mat4 view_transform = mat4(1.f);

void main()
{
	world_pos	= vec3(mesh_transform * vec4(aPos, 1.f));
	gl_Position = view_transform * mesh_transform * vec4(aPos, 1.f);
	uv 			= aUV;

	vec3 N = normalize(mat3(transpose(inverse(mesh_transform))) * aNorm);
	vec3 T = normalize(mat3(mesh_transform) * aTangent);
	vec3 B = normalize(mat3(mesh_transform) * aBitangent);
	TBN    = mat3(T, B, N);
}
