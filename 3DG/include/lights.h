#pragma once
#include <glm/glm.hpp>

static constexpr size_t MAX_LIGHTS = 16;

struct DirectionalLight {
	glm::vec3 color{glm::vec3(1.f, 1.f, 1.f)};
	glm::vec3 direction{glm::vec3(0.f, -1.f, 0.f)};
};

struct PointLight {
	glm::vec3 color{glm::vec3(1.f, 1.f, 1.f)};
	glm::vec3 position{glm::vec3(0.f, 0.f, 0.f)};
};

struct SpotLight {
	glm::vec3 color{glm::vec3(1.f, 1.f, 1.f)};
	glm::vec3 position{glm::vec3(0.f, 0.f, 0.f)};
	glm::vec3 direction{glm::vec3(0.f, -1.f, 0.f)};
};

struct SceneLights {
	DirectionalLight directional;
	PointLight[MAX_LIGHTS] points;
	SpotLight[MAX_LIGHTS] spots;
	glm::vec3 ambient{glm::vec3(0.f, 0.f, 0.f)};
};
