#include "renderer.h"
#include "importer.h"
#include "terrain.h"
#include "freecamera.h"

#include <algorithm>

void DefineGUI();
void resize_window(GLFWwindow* window, int width, int height);

bool viewport_dirty{false};
float aspect_ratio{1.f};

bool is_wireframe{false};
bool lighting_enabled{true};

enum Demo {
	DemoMain,
	DemoSponza,
	DemoLighting,
	DemoCount
};

Scene scenes[static_cast<size_t>(DemoCount)]{};

int main()
{
	GLFWwindow* window{ KeithHelpers::CreateGLFWWindow(960, 960, "3DG") };
	if (!window)
		return -1;
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);

	Renderer renderer = Renderer();

	Mesh terrain_mesh = create_terrain_mesh("Data/Heightmaps/perlin.png", "Data/Textures/grass11.bmp" , 200, 200, 0.5f, 16.f, 0.03f);
	Mesh sponza_mesh = model_to_mesh("Data/Models/Sponza/glTF/Sponza.gltf");
	
	Demo current_scene = DemoMain;

	scenes[DemoMain].lights.ambient = {0.05f, 0.06f, 0.07f};
	scenes[DemoMain].lights.directional.direction = {1.f, -1.f, -0.5f};
	scenes[DemoMain].lights.directional.color = {0.8f, 0.8f, 0.9f};
	scenes[DemoSponza].lights.ambient = {0.1f, 0.1f, 0.1f};
	scenes[DemoSponza].lights.directional.direction = {-0.7f, -1.f, 1.2f};
	scenes[DemoSponza].lights.directional.color = {0.3f, 0.3f, 0.3f};

	scenes[DemoLighting].lights.ambient = {0.1f, 0.1f, 0.1f};
	scenes[DemoLighting].lights.directional.color = {0.0f, 0.0f, 0.0f};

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

	scenes[DemoMain].add_mesh_instance(
		renderer.cube_primitive,
		{.translate = {0.0f, 0.f, -6.f}}
	);

	scenes[DemoMain].add_mesh_instance(
		terrain_mesh,
		{.translate = {-0.f, -13.f, -8.f}}
	);

	scenes[DemoSponza].add_mesh_instance(
		sponza_mesh,
		{.translate = {-0.f, -2.f, 0.f}, .yaw = 1.570796f}
	);

	scenes[DemoLighting].add_mesh_instance(
		renderer.cube_primitive,
		{.translate = {-0.0f, 0.f, -4.f}}
	);

	FreeCamera camera;

	bool changing_scene = false;
	double prev_time = glfwGetTime();
	while (!glfwWindowShouldClose(window))
	{
		float dt = static_cast<float>(glfwGetTime() - prev_time);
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
