#version 460 core

layout(location = 0) out vec4 fragment_colour;
in vec3 norm;
in vec2 uv;
in vec3 world_pos;

struct Material {
	vec3 tint;
	vec3 specular;
	float shininess;
	sampler2D diffuse_map;
	sampler2D specular_map;
	sampler2D normal_map;
};

struct DirectionalLight {
	vec3 direction;
	vec3 color;
};

uniform vec3 view_direction = {0.f, 0.f, 0.f};
uniform vec3 view_position = {0.f, 0.f, 0.f};
uniform vec3 ambient_light = {0.4f, 0.4f, 0.4f};

uniform DirectionalLight directional_light;
uniform Material material;

uniform bool lighting_enabled = true;

vec3 calculate_lighting(void) {
	vec3 L = -normalize(directional_light.direction);
	vec3 N = normalize(norm);
	
	float diffuse_strength = max(dot(N, L), 0);
	vec3 diffuse = (ambient_light + vec3(diffuse_strength)) * material.tint * vec3(texture(material.diffuse_map, uv));

	vec3 R = reflect(L, N);
	vec3 V = -normalize(world_pos - view_position);
	vec3 H = normalize(L + V);

	float specular_strength = pow(max(dot(N, H), 0), material.shininess);
	vec3 specular = specular_strength * material.specular * vec3(texture(material.specular_map, uv));

	vec3 NMap = (vec3(texture(material.normal_map, uv))*2.f)-1.f;

	return directional_light.color * (diffuse + specular);
}

void main(void) {
	if (lighting_enabled) {
		fragment_colour = vec4(calculate_lighting(), 1.f);
	} else {
		fragment_colour = vec4(material.tint, 1.f) * texture(material.diffuse_map, uv);
	}
}
