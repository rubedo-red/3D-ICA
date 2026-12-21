#version 460 core

layout(location = 0) out vec4 fragment_colour;
in mat3 TBN;
in vec2 uv;
in vec3 world_pos;

const uint max_lights = 16;

struct Material {
	vec3 tint;
	vec3 specular;
	vec3 emissive;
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

uniform vec3 spot_light_positions[max_lights];
uniform vec3 spot_light_colors[max_lights];
uniform vec3 spot_light_directions[max_lights];
uniform float spot_light_angles[max_lights];

uniform vec3 view_direction = {0.f, 0.f, 0.f};
uniform vec3 view_position = {0.f, 0.f, 0.f};
uniform vec3 ambient_light = {0.4f, 0.4f, 0.4f};

uniform DirectionalLight directional_light;
uniform Material material;

uniform bool lighting_enabled = true;
uniform bool use_normal_map = true;

struct PhongLight {
	vec3 diffuse;
	vec3 specular;
};

PhongLight blinn_phong(vec3 light_direction, vec3 light_color) {
	vec3 L = normalize(light_direction);
	vec3 N;
	if (use_normal_map)
		N = normalize(TBN*(texture(material.normal_map, uv).rgb*2.f-1.f));
	else
		N = normalize(TBN[2]);
	vec3 V = normalize(view_position - world_pos);
	vec3 H = normalize(L + V);
	
	float diffuse_strength = max(dot(N, L), 0);
	vec3 diffuse = diffuse_strength * light_color;

	float specular_strength = 0.f;
	if (diffuse_strength > 0.0) {
		specular_strength = pow(max(dot(N, H), 0), material.shininess);
	}
	vec3 specular = light_color * specular_strength * material.specular * vec3(texture(material.specular_map, uv));

	return PhongLight(diffuse, specular);
}

PhongLight add_phong_light(PhongLight first, PhongLight second) {
	return PhongLight(first.diffuse + second.diffuse, first.specular + second.specular);
}

void main(void) {
	if (lighting_enabled) {
		PhongLight lighting = PhongLight(vec3(0.f), vec3(0.f));
		vec3 base_color = material.tint * vec3(texture(material.diffuse_map, uv));

		lighting = add_phong_light(lighting, blinn_phong(-directional_light.direction, directional_light.color));

		for (int i=0; i<point_light_count; ++i) {
			vec3 D = point_light_positions[i] - world_pos;
			float dist = length(D);
			lighting = add_phong_light(lighting, blinn_phong(D, point_light_colors[i]/(dist*dist)));
		}

		for (int i=0; i<spot_light_count; ++i) {
			vec3 D = spot_light_positions[i] - world_pos;
			float theta = dot(normalize(D), normalize(-spot_light_directions[i]));
			if (theta > spot_light_angles[i]) {
				float dist = length(D);
				float mult = ((theta - spot_light_angles[i])/spot_light_angles[i])/(dist*dist);
				lighting = add_phong_light(lighting, blinn_phong(D, spot_light_colors[i]*mult));
			}
		}

		lighting.diffuse += ambient_light;
		fragment_colour = vec4(material.emissive + (base_color * lighting.diffuse + lighting.specular), 1.f);
	} else {
		fragment_colour = vec4(material.tint, 1.f) * texture(material.diffuse_map, uv);
	}
}
