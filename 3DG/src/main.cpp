#include "renderer.h"
#include "importer.h"
#include "terrain.h"
#include "freecamera.h"

#include <algorithm>

#define PI 3.1415926535897

void DefineGUI();
void resize_window(GLFWwindow* window, int width, int height);

bool viewport_dirty{false};
float aspect_ratio{1.f};

bool is_wireframe{false};
bool lighting_enabled{true};

enum Demo : size_t { DemoMain, DemoSponza, DemoLighting, DemoCubes, DemoCount };
Scene scenes[DemoCount]{};

int main() {
	GLFWwindow* window{ KeithHelpers::CreateGLFWWindow(960, 960, "3DG") };
	if (!window)
		return -1;
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);
	glfwSetWindowSizeCallback(window, resize_window);

	Renderer renderer = Renderer();

	Model terrain_model = create_terrain_model("Data/Heightmaps/perlin.png", "Data/Textures/grass11.bmp" , 200, 200, 0.5f, 16.f, 0.03f);
	Model lighting_floor_model = create_terrain_model("Data/Heightmaps/perlin.png", "" , 50, 50, 0.5f, 1.f, 0.5f);
	Model sponza_model = import_model("Data/Models/Sponza/glTF/Sponza.gltf");
	
	Demo current_scene = DemoMain;

	scenes[DemoMain].lights.ambient = {0.05f, 0.06f, 0.07f};
	scenes[DemoMain].lights.directional.direction = {1.f, -1.f, -0.5f};
	scenes[DemoMain].lights.directional.color = {0.8f, 0.8f, 0.9f};
	scenes[DemoSponza].lights.ambient = {0.0f, 0.0f, 0.0f};
	scenes[DemoSponza].lights.directional.direction = {-0.7f, -1.f, 1.2f};
	scenes[DemoSponza].lights.directional.color = {0.2f, 0.2f, 0.2f};
	scenes[DemoSponza].lights.add_point_light({
		.color = {20.f, 10.0f, 10.0f},
		.position = {0.0f, 0.f, -5.f}
	});
	scenes[DemoSponza].add_model_instance(
		renderer.cube_primitive,
		{.translate = {0.f, 0.f, -5.f}, .scale = {0.2f, 0.2f, 0.2f}}
	);
	scenes[DemoSponza].lights.add_point_light({
		.color = {10.f, 10.0f, 20.0f},
		.position = {0.0f, 0.f, 5.f}
	});
	scenes[DemoSponza].add_model_instance(
		renderer.cube_primitive,
		{.translate = {0.f, 0.f, 5.f}, .scale = {0.2f, 0.2f, 0.2f}}
	);

	scenes[DemoCubes].lights.ambient = {0.2f, 0.2f, 0.2f};
	scenes[DemoCubes].lights.directional.direction = {1.f, -1.f, 0.f};
	scenes[DemoCubes].lights.directional.color = {0.8f, 0.8f, 0.8f};


	scenes[DemoMain].skybox = {
		"Data/Models/Sky/Clouds/SkyBox_Right.tga",
		"Data/Models/Sky/Clouds/SkyBox_Left.tga",
		"Data/Models/Sky/Clouds/SkyBox_Top.tga",
		"Data/Models/Sky/Clouds/SkyBox_Bottom.tga",
		"Data/Models/Sky/Clouds/SkyBox_Back.tga",
		"Data/Models/Sky/Clouds/SkyBox_Front.tga"
	};

	scenes[DemoSponza].skybox = {
		"Data/Models/Sky/Hills/skybox_right.JPG",
		"Data/Models/Sky/Hills/skybox_left.JPG",
		"Data/Models/Sky/Hills/skybox_top.JPG",
		"Data/Models/Sky/Hills/skybox_bottom.JPG",
		"Data/Models/Sky/Hills/skybox_back.JPG",
		"Data/Models/Sky/Hills/skybox_front.JPG"
	};

	size_t cube = scenes[DemoCubes].add_model_instance(
		renderer.cube_primitive,
		{.translate = {-2.f, 0.f, -8.f}}
	);
	size_t cube2 = scenes[DemoCubes].add_model_instance(
		renderer.cube_primitive,
		{.translate = {0.0f, 0.f, -8.f}}
	);
	size_t cube3 = scenes[DemoCubes].add_model_instance(
		renderer.cube_primitive,
		{.translate = {2.f, 0.f, -8.f}}
	);

	scenes[DemoMain].add_model_instance(
		terrain_model,
		{.translate = {0.f, -13.f, -8.f}}
	);

	scenes[DemoSponza].add_model_instance(
		sponza_model,
		{.translate = {-0.25f, -2.f, 0.f}, .scale = {0.01f, 0.01f, 0.01f}, .yaw = -PI/2}
	);

	scenes[DemoLighting].lights.ambient = {0.f, 0.f, 0.f};
	scenes[DemoLighting].lights.directional.color = {0.0f, 0.0f, 0.0f};
	scenes[DemoLighting].lights.add_point_light({
		.color = {5.f, 0.5f, 0.5f},
	});
	scenes[DemoLighting].lights.add_point_light({
		.color = {0.5f, 0.5f, 5.0f},
	});
	scenes[DemoLighting].lights.add_point_light({
		.color = {0.5f, 5.0f, 0.5f},
	});
	scenes[DemoLighting].add_model_instance(
		renderer.cube_primitive,
		{.translate = {0.0f, 0.f, -4.f}}
	);
	scenes[DemoLighting].add_model_instance(
		renderer.cube_primitive,
		{.translate = {-4.0f, 0.f, -4.f}}
	);
	scenes[DemoLighting].add_model_instance(
		renderer.cube_primitive,
		{.translate = {4.0f, 0.f, -4.f}}
	);
	scenes[DemoLighting].add_model_instance(
		lighting_floor_model,
		{.translate = {0.0f, -1.5f, -4.f}}
	);

	FreeCamera camera;

	bool changing_scene = false;
	double prev_time = glfwGetTime();
	float elapsed_time = 0.f;
	while (!glfwWindowShouldClose(window))
	{
		float dt = static_cast<float>(glfwGetTime() - prev_time);
		elapsed_time += dt;
		prev_time = glfwGetTime();
		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
			glfwSetWindowShouldClose(window, GLFW_TRUE);

		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) 
			camera.rotate_pitch(false, dt);
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) 
			camera.rotate_pitch(true, dt);
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) 
			camera.rotate_yaw(false, dt);
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
			camera.rotate_yaw(true, dt);

		if (camera.dirty_movement_vectors)
			camera.recalculate_movement_vectors();

		if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) 
			camera.move_right(true, dt);
		if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
			camera.move_right(false, dt);
		if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
			camera.move_forward(false, dt);
		if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
			camera.move_forward(true, dt);
		if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
			camera.move_up(false, dt);
		if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
			camera.move_up(true, dt);

		if (!changing_scene) {
			if (glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS) {
				camera.camera = {};
				changing_scene = true;
				current_scene = static_cast<Demo>((current_scene + 1)%DemoCount);
			}
			else if (glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS) {
				camera.camera = {};
				changing_scene = true;
				if (current_scene == 0) current_scene = static_cast<Demo>(DemoCount - 1);
				else current_scene = static_cast<Demo>(current_scene - 1);
			}
		}
		changing_scene = (glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS);

		scenes[DemoCubes].model_instances[cube].root.transform.translate.y = static_cast<float>(sin(elapsed_time*1.f));
		scenes[DemoCubes].model_instances[cube].root.transform.translate.z = static_cast<float>(cos(elapsed_time*1.f))-8.f;
		scenes[DemoCubes].model_instances[cube2].root.transform.yaw += dt;
		scenes[DemoCubes].model_instances[cube2].root.transform.pitch += dt*0.3;
		scenes[DemoCubes].model_instances[cube3].root.transform.scale.y = std::max(1.f+static_cast<float>(sin(elapsed_time*1.f)), 0.1f)/1.5f;
		scenes[DemoCubes].model_instances[cube3].root.transform.scale.x = std::max(1.f+static_cast<float>(sin(elapsed_time*0.7f)), 0.1f)/1.5f;
		scenes[DemoCubes].model_instances[cube3].root.transform.scale.z = std::max(1.f+static_cast<float>(sin(elapsed_time*0.4f)), 0.1f)/1.5f;

		scenes[DemoLighting].lights.point_positions[0] = {sin(elapsed_time)*3.f, 0.f, -4.f + cos(elapsed_time)*3.f};
		scenes[DemoLighting].lights.point_positions[1] = {sin(elapsed_time+(PI*2.f/3.f))*3.f, 0.f, -4.f + cos(elapsed_time+(PI*2.f/3.f))*3.f};
		scenes[DemoLighting].lights.point_positions[2] = {sin(elapsed_time+(PI*4.f/3.f))*3.f, 0.f, -4.f + cos(elapsed_time+(PI*4.f/3.f))*3.f};

		if (viewport_dirty) {
			renderer.set_projection(glm::radians(50.f), aspect_ratio, 0.15f, 1000.f);
			viewport_dirty = false;
		}
		const glm::mat4 view_matrix = camera.camera.calculate_view_matrix();
	
		renderer.set_wireframe(is_wireframe);
		renderer.set_lighting_enable(lighting_enabled);

		renderer.clear();
	
		renderer.render_scene(scenes[current_scene], view_matrix);

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		DefineGUI();

		glDisable(GL_FRAMEBUFFER_SRGB);
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
		glEnable(GL_FRAMEBUFFER_SRGB);
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}

void DefineGUI()
{
	{
		ImGui::Begin("3DG");
		ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
		ImGui::Checkbox("Lighting", &lighting_enabled);
		ImGui::Checkbox("Wireframe", &is_wireframe);
		ImGui::End();
	}
}

void resize_window(GLFWwindow* window, int width, int height) {
	// so the compiler doesnt complain
	(void)window;
	glViewport(0, 0, width, height);
	aspect_ratio = (float)width / (float)height;
	viewport_dirty = true;
}
