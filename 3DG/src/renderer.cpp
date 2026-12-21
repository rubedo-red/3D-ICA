#include "renderer.h"
#include "logging.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

Renderer::Renderer() :
  cube_primitive(cube_data, sizeof(cube_data)/sizeof(VertexData), cube_indices, sizeof(cube_indices)/sizeof(GLuint), cube_primitive_meshes(), cube_primitive_root())
{
	set_default_flags();
	create_mesh_shader();
	mesh_uniforms = MeshShaderUniformLocations{mesh_shader};
	create_skybox();
	create_skybox_shader();
	if (default_texture == 0) create_default_texture();
	set_projection(glm::radians(50.f), 1.f, 0.15f, 1000.f);
}

//could use a macro for this, probably. also UBO?
MeshShaderUniformLocations::MeshShaderUniformLocations(GLuint mesh_shader) {
	material_tint					= glGetUniformLocation(mesh_shader, "material.tint");
	material_specular				= glGetUniformLocation(mesh_shader, "material.specular");
	material_shininess				= glGetUniformLocation(mesh_shader, "material.shininess");
	material_emissive				= glGetUniformLocation(mesh_shader, "material.emissive");
	material_diffuse_map			= glGetUniformLocation(mesh_shader, "material.diffuse_map");
	material_specular_map			= glGetUniformLocation(mesh_shader, "material.specular_map");
	material_normal_map				= glGetUniformLocation(mesh_shader, "material.normal_map");
	directional_light_direction		= glGetUniformLocation(mesh_shader, "directional_light.direction");
	directional_light_color			= glGetUniformLocation(mesh_shader, "directional_light.color");
	view_direction					= glGetUniformLocation(mesh_shader, "view_direction");
	view_position					= glGetUniformLocation(mesh_shader, "view_position");
	ambient_light					= glGetUniformLocation(mesh_shader, "ambient_light");
	lighting_enabled				= glGetUniformLocation(mesh_shader, "lighting_enabled");
	mesh_transform 					= glGetUniformLocation(mesh_shader, "mesh_transform");
	view_transform 					= glGetUniformLocation(mesh_shader, "view_transform");
	point_light_positions			= glGetUniformLocation(mesh_shader, "point_light_positions");
	point_light_colors				= glGetUniformLocation(mesh_shader, "point_light_colors");
	point_light_count				= glGetUniformLocation(mesh_shader, "point_light_count");
	spot_light_positions			= glGetUniformLocation(mesh_shader, "spot_light_positions");
	spot_light_colors				= glGetUniformLocation(mesh_shader, "spot_light_colors");
	spot_light_count				= glGetUniformLocation(mesh_shader, "spot_light_count");
	spot_light_directions			= glGetUniformLocation(mesh_shader, "spot_light_directions");
	spot_light_angles				= glGetUniformLocation(mesh_shader, "spot_light_angles");
	use_normal_map					= glGetUniformLocation(mesh_shader, "use_normal_map");
}

void Renderer::set_wireframe(bool enable) {
	glPolygonMode(GL_FRONT_AND_BACK, enable ? GL_LINE : GL_FILL);
}

void Renderer::set_lighting_enable(bool enable) {
	glUseProgram(mesh_shader);
	glUniform1i(mesh_uniforms.lighting_enabled, enable);
}

void Renderer::create_skybox() {
	glGenVertexArrays(1, &skybox_vao);
	glGenBuffers(1, &skybox_vbo);
	glGenBuffers(1, &skybox_ebo);
	glBindVertexArray(skybox_vao);

	glBindBuffer(GL_ARRAY_BUFFER, skybox_vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(cube_verts), cube_verts, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, skybox_ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(skybox_indices), skybox_indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(GLfloat), (void*)0);
	glEnableVertexAttribArray(0);

	glBindVertexArray(0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Renderer::set_default_flags() {
	glEnable(GL_MULTISAMPLE);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);
	glEnable(GL_FRAMEBUFFER_SRGB);
#if defined(_DEBUG)			
	int flags{ 0 };
	glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
	if (flags & GL_CONTEXT_FLAG_DEBUG_BIT)
	{
		// initialize debug output 
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageCallback(KeithHelpers::glDebugOutput, nullptr);
		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
	}
#endif
}

void Renderer::create_skybox_shader() {
	GLuint vertexShader = KeithHelpers::LoadAndCompileShader(GL_VERTEX_SHADER, "Data/Shaders/skybox_shader.vert");
	GLuint fragmentShader = KeithHelpers::LoadAndCompileShader(GL_FRAGMENT_SHADER, "Data/Shaders/skybox_shader.frag");
	skybox_shader = glCreateProgram();
	glAttachShader(skybox_shader, vertexShader);
	glAttachShader(skybox_shader, fragmentShader);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	KeithHelpers::LinkProgramShaders(skybox_shader);
}

void Renderer::create_mesh_shader() {
	GLuint vertexShader = KeithHelpers::LoadAndCompileShader(GL_VERTEX_SHADER, "Data/Shaders/mesh_shader.vert");
	GLuint fragmentShader = KeithHelpers::LoadAndCompileShader(GL_FRAGMENT_SHADER, "Data/Shaders/mesh_shader.frag");
	mesh_shader = glCreateProgram();
	glAttachShader(mesh_shader, vertexShader);
	glAttachShader(mesh_shader, fragmentShader);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	KeithHelpers::LinkProgramShaders(mesh_shader);
}

void Renderer::set_projection(float fov_y, float aspect, float near_dist, float far_dist) {
	float fov_x = 2*glm::atan(aspect * glm::tan(fov_y/2));
	projection_matrix = glm::mat4(
		1.f/glm::tan(fov_x/2.f), 0.f, 0.f, 0.f,
		0.f, 1.f/glm::tan(fov_y/2.f), 0.f, 0.f,
		0.f, 0.f, -(far_dist+near_dist)/(far_dist-near_dist), -1.f,
		0.f, 0.f, -2.f*(far_dist*near_dist)/(far_dist-near_dist), 0.f
	);
}

void Renderer::clear() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::render_scene(const Scene& scene, const Camera& camera) {
	glm::mat4 view_matrix = camera.calculate_view_matrix();

	glUseProgram(skybox_shader);
	GLuint transform_loc = glGetUniformLocation(skybox_shader, "transform");
	glm::mat4 trans = projection_matrix * glm::mat4(glm::mat3(view_matrix));
	glUniformMatrix4fv(transform_loc, 1, GL_FALSE, glm::value_ptr(trans));
	render_skybox(scene.skybox);

	glUseProgram(mesh_shader);

	// UBO would be good here (?)
	glUniform1ui(mesh_uniforms.point_light_count, scene.lights.num_point_lights);
	glUniform3fv(mesh_uniforms.point_light_positions, scene.lights.num_point_lights, glm::value_ptr(scene.lights.point_positions[0]));
	glUniform3fv(mesh_uniforms.point_light_colors, scene.lights.num_point_lights, glm::value_ptr(scene.lights.point_colors[0]));
	glUniform1ui(mesh_uniforms.spot_light_count, scene.lights.num_spot_lights);
	glUniform3fv(mesh_uniforms.spot_light_positions, scene.lights.num_spot_lights, glm::value_ptr(scene.lights.spot_positions[0]));
	glUniform3fv(mesh_uniforms.spot_light_colors, scene.lights.num_spot_lights, glm::value_ptr(scene.lights.spot_colors[0]));
	glUniform3fv(mesh_uniforms.spot_light_directions, scene.lights.num_spot_lights, glm::value_ptr(scene.lights.spot_directions[0]));
	glUniform1fv(mesh_uniforms.spot_light_angles, scene.lights.num_spot_lights, &scene.lights.spot_angles[0]);
	glUniform3fv(mesh_uniforms.directional_light_direction, 1, glm::value_ptr(scene.lights.directional.direction));
	glUniform3fv(mesh_uniforms.directional_light_color, 1, glm::value_ptr(scene.lights.directional.color));
	glUniform3fv(mesh_uniforms.ambient_light, 1, glm::value_ptr(scene.lights.ambient));

	glUniform3f(mesh_uniforms.view_direction, -view_matrix[0][2], -view_matrix[1][2], -view_matrix[2][2]);
	glUniform3f(mesh_uniforms.view_position, camera.position.x, camera.position.y, camera.position.z);
	glUniformMatrix4fv(mesh_uniforms.view_transform, 1, GL_FALSE, glm::value_ptr(projection_matrix*view_matrix));

	for (auto& model: scene.model_instances) render_model(model);
}

void Renderer::render_model_node(const ModelInstance& model_instance, const ModelNode& node, glm::mat4 transform) {
	glm::mat4 trans = transform * node.transform.matrix();
	for (auto& mesh_index : node.meshes) {
		const Mesh& mesh = model_instance.model->get_mesh(mesh_index);

		glActiveTexture(GL_TEXTURE0);
		if (mesh.material.diffuse_texture != 0)
			glBindTexture(GL_TEXTURE_2D, mesh.material.diffuse_texture);
		else
			glBindTexture(GL_TEXTURE_2D, default_texture);
		glActiveTexture(GL_TEXTURE1);
		if (mesh.material.specular_texture != 0)
			glBindTexture(GL_TEXTURE_2D, mesh.material.specular_texture);
		else 
			glBindTexture(GL_TEXTURE_2D, default_texture);
		glActiveTexture(GL_TEXTURE2);
		if (mesh.material.normal_texture != 0)
			glBindTexture(GL_TEXTURE_2D, mesh.material.normal_texture);
		else
			glBindTexture(GL_TEXTURE_2D, default_normal_map);
		glUniform1i(mesh_uniforms.use_normal_map, (mesh.material.normal_texture != 0));
		glActiveTexture(GL_TEXTURE0);

		glUniform1i(mesh_uniforms.material_diffuse_map, 0);
		glUniform1i(mesh_uniforms.material_specular_map, 1);
		glUniform1i(mesh_uniforms.material_normal_map, 2);

		glUniform3fv(mesh_uniforms.material_tint, 1, glm::value_ptr(mesh.material.tint*node.color));
		glUniform3fv(mesh_uniforms.material_specular, 1, glm::value_ptr(mesh.material.specular));
		glUniform3fv(mesh_uniforms.material_emissive, 1, glm::value_ptr(mesh.material.emissive+node.emissive));
		glUniform1f(mesh_uniforms.material_shininess, mesh.material.shininess);

		glUniformMatrix4fv(mesh_uniforms.mesh_transform, 1, GL_FALSE, glm::value_ptr(trans));
		glDrawElements(GL_TRIANGLES, mesh.element_count, GL_UNSIGNED_INT, (void*)(mesh.start_index*sizeof(GLuint)));
	}

	for (auto& child: node.children) {
		render_model_node(model_instance, child, trans);
	}
}

void Renderer::render_model(const ModelInstance& model_instance) {
	glUseProgram(mesh_shader);
	glBindVertexArray(model_instance.model->VAO);

	render_model_node(model_instance, model_instance.root);

	glBindVertexArray(0);
	glBindTexture(GL_TEXTURE_2D, 0);
}

void Renderer::render_skybox(const Skybox& skybox) {
	// dont use depth when drawing skybox, it needs to be below the rest of the scene
	glDepthMask(GL_FALSE);

	glUseProgram(skybox_shader);
	glBindVertexArray(skybox_vao);

	glBindTexture(GL_TEXTURE_CUBE_MAP, skybox.texture);

	glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (void*)0);

	glBindVertexArray(0);
	glBindTexture(GL_TEXTURE_2D, 0);

	glDepthMask(GL_TRUE);
}

Renderer::~Renderer() {
	glDeleteProgram(mesh_shader);
	glDeleteProgram(skybox_shader);
	glDeleteBuffers(1, &skybox_vbo);
	glDeleteBuffers(1, &skybox_ebo);
	glDeleteVertexArrays(1, &skybox_vao);
}
