#include "primitives.h"

std::vector<Mesh> cube_primitive_meshes() {
	std::vector<Mesh> result;
	for (size_t i = 0; i < 6; i++) {
		Material mat = {
			.specular = {0.3f, 0.3f, 0.3f},
			.tint = primitive_colors[i%(sizeof(primitive_colors)/sizeof(glm::vec3))]
		};
		Mesh m = {
			.element_count = 6,
			.start_index = static_cast<GLsizei>(6*i),
			.material = mat
		};
		result.push_back(m);
	}
	return result;
}

ModelNode cube_primitive_root() {
	ModelNode result;
	for (size_t i = 0; i < 6; i++) {
		result.meshes.push_back(i);
	}
	return result;
}

void create_default_texture() {
	static constexpr GLubyte default_texture_data[] = {
		255, 255, 255
	};
	static constexpr GLubyte default_normal_map_data[] = {
		128, 128, 255
	};
	// this must live for the entire duration of the program, so we dont need to worry about deletion
	glGenTextures(1, &default_texture);
	glBindTexture(GL_TEXTURE_2D, default_texture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, default_texture_data);
	glBindTexture(GL_TEXTURE_2D, 0);

	glGenTextures(1, &default_normal_map);
	glBindTexture(GL_TEXTURE_2D, default_normal_map);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, default_normal_map_data);
	glBindTexture(GL_TEXTURE_2D, 0);
}
