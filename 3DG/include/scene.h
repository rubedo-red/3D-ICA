#pragma once
#include "Keith_Helpers.h"
#include "skybox.h"
#include "mesh.h"
#include "lights.h"

struct SceneLights {
	DirectionalLight directional;
	size_t num_point_lights = 0;
	size_t num_spot_lights = 0;
	PointLight points[MAX_LIGHTS] = {};
	SpotLight spots[MAX_LIGHTS] = {};
	glm::vec3 ambient{glm::vec3(0.f, 0.f, 0.f)};
};

class Scene {
public:
	Scene() = default;
	~Scene() = default; 

	SceneLights lights; 
	Skybox skybox;
	std::vector<MeshInstance> mesh_instances;

	size_t add_mesh_instance(Mesh& mesh, const Transform& transform);
};
