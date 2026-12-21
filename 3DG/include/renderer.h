#pragma once
#include "primitives.h"
#include "camera.h"
#include "scene.h"

struct MeshShaderUniformLocations {
	GLuint material_tint{0};
	GLuint material_specular{0};
	GLuint material_shininess{0};
	GLuint material_emissive{0};
	GLuint material_diffuse_map{0};
	GLuint material_specular_map{0};
	GLuint material_normal_map{0};
	GLuint directional_light_direction{0};
	GLuint directional_light_color{0};
	GLuint view_direction{0};
	GLuint view_position{0};
	GLuint ambient_light{0};
	GLuint lighting_enabled{0};
	GLuint mesh_transform{0};
	GLuint view_transform{0};
	GLuint point_light_positions{0};
	GLuint point_light_colors{0};
	GLuint point_light_count{0};
	GLuint spot_light_positions{0};
	GLuint spot_light_directions{0};
	GLuint spot_light_angles{0};
	GLuint spot_light_colors{0};
	GLuint spot_light_count{0};
	GLuint use_normal_map{0};

	MeshShaderUniformLocations() {};
	MeshShaderUniformLocations(GLuint shader_program);
};

class Renderer {
public:
	Renderer();
	~Renderer();

	void clear();
	void render_scene(const Scene& scene, const Camera& camera);
	void set_projection(float fov_y, float aspect, float near_dist, float far_dist);
	void set_wireframe(bool enable);
	void set_lighting_enable(bool enable);

	glm::mat4 projection_matrix{glm::mat4{1.f}};

	Model cube_primitive;
private:
	
	MeshShaderUniformLocations mesh_uniforms;

	GLuint mesh_shader{0};
	GLuint skybox_shader{0};
	
	// models that should only be stored once and are used everywhere should be stored directly in the renderer
	GLuint skybox_vao{0};
	GLuint skybox_vbo{0};
	GLuint skybox_ebo{0};

	void render_model(const ModelInstance& model_instance);
	void render_skybox(const Skybox& skybox);
	void render_model_node(const ModelInstance& model_instance, const ModelNode& node, glm::mat4 transform=glm::mat4(1.f));

	void set_default_flags();
	void create_mesh_shader();
	void create_skybox_shader();
	void create_skybox();
};
