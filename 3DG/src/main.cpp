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

enum Demo : size_t { DemoMain, DemoSponza, DemoLighting, DemoSpotlight, DemoArm, DemoCubes, DemoCount };
Scene scenes[DemoCount]{};
Demo current_scene{DemoMain};
FreeCamera camera;

void increment_current_scene() {
	current_scene = static_cast<Demo>((current_scene+1)%DemoCount);
	camera.camera = {};
}

void decrement_current_scene() {
	if (current_scene == 0) current_scene = static_cast<Demo>(DemoCount - 1);
	else current_scene = static_cast<Demo>(current_scene - 1);
	camera.camera = {};
}

int main() {
	GLFWwindow* window{ KeithHelpers::CreateGLFWWindow(960, 960, "3DG") };
	if (!window)
		return -1;
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);
	glfwSetWindowSizeCallback(window, resize_window);

	Renderer renderer = Renderer();

	Model terrain_model = create_terrain_model("Data/Heightmaps/perlin.png", "Data/Textures/grass11.bmp" , 200, 200, 3.0f, 32.f, 0.005f);
	Model lighting_floor_model = create_terrain_model("Data/Heightmaps/perlin.png", "" , 50, 50, 0.5f, 1.f, 0.5f);
	Model sponza_model = import_model("Data/Models/Sponza/glTF/Sponza.gltf");
	Model arm_model = import_model("Data/Models/Arm.glb");
	
	{ // Main Demo
		scenes[DemoMain].name = "Main";

		scenes[DemoMain].lights.ambient = {0.07f, 0.065f, 0.06f};
		scenes[DemoMain].lights.directional.direction = {0.5f, -0.5f, 1.f};
		scenes[DemoMain].lights.directional.color = {0.9f, 0.85f, 0.75f};

		scenes[DemoMain].skybox = {
			"Data/Models/Sky/Hills/skybox_right.JPG",
			"Data/Models/Sky/Hills/skybox_left.JPG",
			"Data/Models/Sky/Hills/skybox_top.JPG",
			"Data/Models/Sky/Hills/skybox_bottom.JPG",
			"Data/Models/Sky/Hills/skybox_back.JPG",
			"Data/Models/Sky/Hills/skybox_front.JPG"
		};

		scenes[DemoMain].add_model_instance(
			terrain_model,
			{.translate = {0.f, -24.f, -8.f}}
		);
	}

	{ // Sponza / Lighting Demo
		scenes[DemoSponza].name = "Sponza";
		scenes[DemoSponza].lights.ambient = {0.0f, 0.0f, 0.0f};
		scenes[DemoSponza].lights.directional.direction = {-0.7f, -1.f, 1.2f};
		scenes[DemoSponza].lights.directional.color = {0.2f, 0.2f, 0.2f};

		scenes[DemoSponza].lights.add_point_light({
			.color		= {10.f, 10.0f, 20.0f},
			.position	= {0.0f, 0.f, 5.f}});

		scenes[DemoSponza].lights.add_point_light({
			.color		= {20.f, 10.0f, 10.0f},
			.position	= {0.0f, 0.f, -5.f}});

		size_t red_light = scenes[DemoSponza].add_model_instance(
			renderer.cube_primitive, {
			.translate	= {0.f, 0.f, -5.f}, 
			.scale		= {0.2f, 0.2f, 0.2f}});

		size_t blue_light = scenes[DemoSponza].add_model_instance(
			renderer.cube_primitive, {
			.translate	= {0.f, 0.f, 5.f}, 
			.scale		= {0.2f, 0.2f, 0.2f}});

		scenes[DemoSponza].model_instances[red_light].root.color = {0.f, 0.f, 0.f};
		scenes[DemoSponza].model_instances[blue_light].root.color = {0.f, 0.f, 0.f};
		scenes[DemoSponza].model_instances[red_light].root.emissive = {1.f, 0.5f, 0.5f};
		scenes[DemoSponza].model_instances[blue_light].root.emissive = {0.5f, 0.5f, 1.f};
		scenes[DemoSponza].skybox = {
			"Data/Models/Sky/Mountains/2.jpg",
			"Data/Models/Sky/Mountains/4.jpg",
			"Data/Models/Sky/Mountains/6.jpg",
			"Data/Models/Sky/Mountains/5.jpg",
			"Data/Models/Sky/Mountains/3.jpg",
			"Data/Models/Sky/Mountains/1.jpg"
		};

		scenes[DemoSponza].add_model_instance(
			sponza_model,
			{.translate = {-0.25f, -2.f, 0.f}, .scale = {0.01f, 0.01f, 0.01f}, .yaw = -PI/2}
		);
	}

	size_t arm, arm2;
	{ // Hierarchical Transform Demo
		scenes[DemoArm].name = "Heirarchy";

		scenes[DemoArm].skybox = {
			"Data/Models/Sky/Clouds/SkyBox_Right.tga",
			"Data/Models/Sky/Clouds/SkyBox_Left.tga",
			"Data/Models/Sky/Clouds/SkyBox_Top.tga",
			"Data/Models/Sky/Clouds/SkyBox_Bottom.tga",
			"Data/Models/Sky/Clouds/SkyBox_Back.tga",
			"Data/Models/Sky/Clouds/SkyBox_Front.tga"
		};

		scenes[DemoArm].lights.ambient = {0.1f, 0.1f, 0.1f};
		arm = scenes[DemoArm].add_model_instance(
			arm_model,
			{.translate = {-2.f, 0.f, -8.f}, .scale = {0.5f, 0.5f, 0.5f}, .yaw = PI/2.f}
		);
		arm2 = scenes[DemoArm].add_model_instance(
			arm_model,
			{.translate = {2.f, 0.f, -8.f}, .scale = {0.3f, 0.3f, 0.3f}, .pitch = PI/4.f, .yaw = PI/2.f}
		);
	}

	{ // Pointlight Demo
		scenes[DemoLighting].name = "Point Lights";

		scenes[DemoLighting].lights.ambient = {0.f, 0.f, 0.f};
		scenes[DemoLighting].lights.directional.color = {0.0f, 0.0f, 0.0f};

		scenes[DemoLighting].lights.add_point_light({
			.color = {5.f, 0.5f, 0.5f}});

		scenes[DemoLighting].lights.add_point_light({
			.color = {0.5f, 0.5f, 5.0f}});

		scenes[DemoLighting].lights.add_point_light({
			.color = {0.5f, 5.0f, 0.5f}});

		scenes[DemoLighting].add_model_instance(
			renderer.cube_primitive,
			{.translate = {0.0f, 0.f, -4.f}});

		scenes[DemoLighting].add_model_instance(
			renderer.cube_primitive,
			{.translate = {-4.0f, 0.f, -4.f}});

		scenes[DemoLighting].add_model_instance(
			renderer.cube_primitive,
			{.translate = {4.0f, 0.f, -4.f}});

		scenes[DemoLighting].add_model_instance(
			lighting_floor_model,
			{.translate = {0.0f, -1.5f, -4.f}});
	}

	{ //Spotlight Demo
		scenes[DemoSpotlight].name = "Spot Lights";
		
		scenes[DemoSpotlight].lights.directional.color = {0.f, 0.f, 0.f};
		scenes[DemoSpotlight].add_model_instance(
			lighting_floor_model,
			{.translate = {0.0f, -3.f, -8.f}, .yaw = -PI/2});

		scenes[DemoSpotlight].add_model_instance(
			lighting_floor_model,
			{.translate = {0.0f, 3.f, -8.f}, .roll = PI, .yaw = -PI/2});

		scenes[DemoSpotlight].lights.add_spot_light({
			.color = {10.f, 10.f, 5.f},
			.position = {-3.f, 0.f, -8.f},
			.direction = {0.f, -1.f, 0.f},
			.angle = 0.6f});

		scenes[DemoSpotlight].lights.add_spot_light({
			.color = {10.f, 5.f, 10.f},
			.position = {3.f, 0.f, -8.f},
			.direction = {0.f, 1.f, 0.f},
			.angle = 0.6f});

		size_t light1 = scenes[DemoSpotlight].add_model_instance(
			renderer.cube_primitive, {
			.translate	= {3.f, 0.f, -8.f}, 
			.scale		= {0.2f, 0.2f, 0.2f}});

		size_t light2 = scenes[DemoSpotlight].add_model_instance(
			renderer.cube_primitive, {
			.translate	= {-3.f, 0.f, -8.f}, 
			.scale		= {0.2f, 0.2f, 0.2f}});

		scenes[DemoSpotlight].model_instances[light1].root.color = {0.f, 0.f, 0.f};
		scenes[DemoSpotlight].model_instances[light2].root.color = {0.f, 0.f, 0.f};
		scenes[DemoSpotlight].model_instances[light1].root.emissive = {1.f, 0.5f, 1.f};
		scenes[DemoSpotlight].model_instances[light2].root.emissive = {1.f, 1.f, 0.5f};
	}

	size_t cube, cube2, cube3;
	{ // Cubes Demo
		scenes[DemoCubes].name = "Cubes";
		
		scenes[DemoCubes].lights.ambient = {0.2f, 0.2f, 0.2f};
		scenes[DemoCubes].lights.directional.direction = {1.f, -1.f, 0.f};
		scenes[DemoCubes].lights.directional.color = {0.8f, 0.8f, 0.8f};
		cube = scenes[DemoCubes].add_model_instance(
			renderer.cube_primitive,
			{.translate = {-2.f, 0.f, -8.f}}
		);
		cube2 = scenes[DemoCubes].add_model_instance(
			renderer.cube_primitive,
			{.translate = {0.0f, 0.f, -8.f}}
		);
		cube3 = scenes[DemoCubes].add_model_instance(
			renderer.cube_primitive,
			{.translate = {2.f, 0.f, -8.f}}
		);
	}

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
				changing_scene = true;
				increment_current_scene();
			}
			else if (glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS) {
				changing_scene = true;
				decrement_current_scene();
			}
		}
		changing_scene = (glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS);

		// update cube demo
		scenes[DemoCubes].model_instances[cube].root.transform.translate.y = static_cast<float>(sin(elapsed_time*1.f));
		scenes[DemoCubes].model_instances[cube].root.transform.translate.z = static_cast<float>(cos(elapsed_time*1.f))-8.f;
		scenes[DemoCubes].model_instances[cube2].root.transform.yaw += dt;
		scenes[DemoCubes].model_instances[cube2].root.transform.pitch += dt*0.3;
		scenes[DemoCubes].model_instances[cube3].root.transform.scale.y = std::max(1.f+static_cast<float>(sin(elapsed_time*1.f)), 0.1f)/1.5f;
		scenes[DemoCubes].model_instances[cube3].root.transform.scale.x = std::max(1.f+static_cast<float>(sin(elapsed_time*0.7f)), 0.1f)/1.5f;
		scenes[DemoCubes].model_instances[cube3].root.transform.scale.z = std::max(1.f+static_cast<float>(sin(elapsed_time*0.4f)), 0.1f)/1.5f;

		// update point light demo
		scenes[DemoLighting].lights.point_positions[0] = {sin(elapsed_time)*3.f, 0.f, -4.f + cos(elapsed_time)*3.f};
		scenes[DemoLighting].lights.point_positions[1] = {sin(elapsed_time+(PI*2.f/3.f))*3.f, 0.f, -4.f + cos(elapsed_time+(PI*2.f/3.f))*3.f};
		scenes[DemoLighting].lights.point_positions[2] = {sin(elapsed_time+(PI*4.f/3.f))*3.f, 0.f, -4.f + cos(elapsed_time+(PI*4.f/3.f))*3.f};

		// update spotlight demo
		scenes[DemoSpotlight].lights.spot_directions[0] = {0.f, -1.f, cos(elapsed_time)};
		scenes[DemoSpotlight].lights.spot_directions[1] = {0.f, 1.f, sin(elapsed_time)};

		// update arm demo
		scenes[DemoArm].model_instances[arm].root.transform.roll += dt*0.5;
		scenes[DemoArm].model_instances[arm].root.children[0].transform.yaw = cos(elapsed_time)*2.f;
		scenes[DemoArm].model_instances[arm].root.children[0].children[0].transform.pitch = (sin(elapsed_time*3.f)+1.f)/2.f;
		scenes[DemoArm].model_instances[arm].root.children[0].children[1].transform.pitch = (sin(elapsed_time*3.f)+1.f)/2.f;

		scenes[DemoArm].model_instances[arm2].root.transform.yaw -= dt*0.7;
		scenes[DemoArm].model_instances[arm2].root.children[0].transform.yaw = sin(elapsed_time*0.9f)*2.f;
		scenes[DemoArm].model_instances[arm2].root.children[0].children[0].transform.pitch = (sin(elapsed_time*2.f)+1.f)/2.f;
		scenes[DemoArm].model_instances[arm2].root.children[0].children[1].transform.pitch = (cos(elapsed_time*2.f)+1.f)/2.f;

		if (viewport_dirty) {
			renderer.set_projection(glm::radians(50.f), aspect_ratio, 0.15f, 1000.f);
			viewport_dirty = false;
		}
	
		renderer.set_wireframe(is_wireframe);
		renderer.set_lighting_enable(lighting_enabled);

		renderer.clear();
	
		renderer.render_scene(scenes[current_scene], camera.camera);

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
		if (ImGui::Button("<")) {decrement_current_scene();}			ImGui::SameLine();
		ImGui::TextUnformatted(scenes[current_scene].name.c_str());		ImGui::SameLine();
		if (ImGui::Button(">")) {increment_current_scene();}
		ImGui::Checkbox("Lighting",		&lighting_enabled);				ImGui::SameLine();
		ImGui::Checkbox("Wireframe",	&is_wireframe);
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
