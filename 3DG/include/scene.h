#pragma once
#include "Keith_Helpers.h"
#include "skybox.h"
#include "mesh.h"
#include "lights.h"

struct SceneLights {
	DirectionalLight directional;
	GLuint num_point_lights = 0;
	GLuint num_spot_lights = 0;
	glm::vec3 point_positions[MAX_LIGHTS] = {};
	glm::vec3 point_colors[MAX_LIGHTS] = {};
	glm::vec3 ambient{glm::vec3(0.f, 0.f, 0.f)};

	inline void add_point_light(PointLight point_light) {
		if (num_point_lights == MAX_LIGHTS) return;
		point_colors[num_point_lights] = point_light.color;
		point_positions[num_point_lights] = point_light.position;
		++num_point_lights;
	}
};

class Scene {
public:
	Scene() = default;
	~Scene() = default; 

	SceneLights lights; 
	Skybox skybox;
	std::vector<ModelInstance> model_instances;
	std::string name{"Unnamed"};

	size_t add_model_instance(Model& model, const Transform& transform);
};
