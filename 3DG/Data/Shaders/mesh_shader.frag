#version 460 core

layout(location = 0) out vec4 fragment_colour;
in vec3 norm;
in vec2 uv;
in vec3 world_pos;

const uint max_lights = 16;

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

uniform uint point_light_count = 0;
uniform uint spot_light_count = 0;

uniform vec3 point_light_positions[max_lights];
uniform vec3 point_light_colors[max_lights];

uniform vec3 view_direction = {0.f, 0.f, 0.f};
uniform vec3 view_position = {0.f, 0.f, 0.f};
uniform vec3 ambient_light = {0.4f, 0.4f, 0.4f};

uniform DirectionalLight directional_light;
uniform Material material;

uniform bool lighting_enabled = true;

struct PhongLight {
	vec3 diffuse;
	vec3 specular;
};

PhongLight blinn_phong(vec3 light_direction, vec3 light_color) {
	vec3 L = -normalize(light_direction);
	vec3 N = normalize(norm);
	
	float diffuse_strength = max(dot(N, L), 0);
	vec3 diffuse = diffuse_strength * light_color;

	vec3 R = reflect(L, N);
	vec3 V = -normalize(world_pos - view_position);
	vec3 H = normalize(L + V);

	float specular_strength = pow(max(dot(N, H), 0), material.shininess);
	vec3 specular = light_color * specular_strength * material.specular * vec3(texture(material.specular_map, uv));

	vec3 NMap = (vec3(texture(material.normal_map, uv))*2.f)-1.f;

	return PhongLight(diffuse, specular);
}

PhongLight add_phong_light(PhongLight first, PhongLight second) {
	return PhongLight(first.diffuse + second.diffuse, first.specular + second.specular);
}

void main(void) {
	if (lighting_enabled) {
		PhongLight lighting = PhongLight(vec3(0.f), vec3(0.f));
		vec3 base_color = material.tint * vec3(texture(material.diffuse_map, uv));

		lighting = add_phong_light(lighting, blinn_phong(directional_light.direction, directional_light.color));

		for (int i=0; i<point_light_count; ++i) {
			vec3 D =  world_pos - point_light_positions[i];
			float dist = length(D);
			lighting = add_phong_light(lighting, blinn_phong(D, point_light_colors[i]/(dist*dist)));
		}

		lighting.diffuse += ambient_light;
		fragment_colour = vec4((base_color * lighting.diffuse + lighting.specular), 1.f);
	} else {
		fragment_colour = vec4(material.tint, 1.f) * texture(material.diffuse_map, uv);
	}
}
