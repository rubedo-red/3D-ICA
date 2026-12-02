#include "renderer.h"
#include "importer.h"
#include "terrain.h"
#include "freecamera.h"

#include <algorithm>

GLFWwindow* CreateGLFWWindow(int width, int height, const std::string& title);
void DefineGUI();
void resize_window(GLFWwindow* window, int width, int height);

bool viewport_dirty{false};
float aspect_ratio{1.f};

bool is_wireframe{false};
bool lighting_enabled{true};

int main()
{
	GLFWwindow* window{ CreateGLFWWindow(960, 960, "3DG") };
	if (!window)
		return -1;
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);

	Renderer renderer = Renderer();

	Mesh sponza_mesh = model_to_mesh("Data/Models/Sponza/glTF/Sponza.gltf");

	Mesh terrain_mesh = create_terrain_mesh("Data/Heightmaps/perlin.png", "Data/Textures/grass11.bmp" , 200, 200, 0.5f, 16.f, 0.03f);
	
	Scene scene;

	scene.lights.ambient = {0.3f, 0.3f, 0.3f};
	scene.lights.directional.direction = {1.f, -1.f, -0.5f};
	scene.lights.directional.color = {0.8f, 0.8f, 0.9f};

	Skybox skybox{
		"Data/Models/Sky/Clouds/SkyBox_Right.tga",
		"Data/Models/Sky/Clouds/SkyBox_Left.tga",
		"Data/Models/Sky/Clouds/SkyBox_Top.tga",
		"Data/Models/Sky/Clouds/SkyBox_Bottom.tga",
		"Data/Models/Sky/Clouds/SkyBox_Back.tga",
		"Data/Models/Sky/Clouds/SkyBox_Front.tga"
	};
	scene.skybox = std::move(skybox);

	FreeCamera camera;
	camera.camera.position = {0.f, 2.f, 4.f};

	MeshInstance cube = renderer.cube_primitive.instance();
	cube.transform.translate = {-0.25f, 1.5f, -3.f};
	scene.mesh_instances.push_back(cube);

	MeshInstance sponza = sponza_mesh.instance();
	sponza.transform.yaw = 1.57079632679f;
	scene.mesh_instances.push_back(sponza);

	MeshInstance terrain = terrain_mesh.instance();
	terrain.transform.translate = { 0.f, -11.f, 0.f };
	scene.mesh_instances.push_back(terrain);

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

		if (viewport_dirty) {
			renderer.set_projection(glm::radians(50.f), aspect_ratio, 0.15f, 1000.f);
			viewport_dirty = false;
		}
		const glm::mat4 view_matrix = camera.camera.calculate_view_matrix();
	
		renderer.set_wireframe(is_wireframe);
		renderer.set_lighting_enable(lighting_enabled);

		renderer.clear();
	
		renderer.render_scene(scene, view_matrix);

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

GLFWwindow* CreateGLFWWindow(int width, int height, const std::string& title)
{
	if (!glfwInit())
	{
		std::cout << "Failed to initialise GLFW" << std::endl;
		return nullptr;
	}

	std::cout << "GLFW initialised" << std::endl;

	glfwWindowHint(GLFW_RED_BITS, 8);
	glfwWindowHint(GLFW_GREEN_BITS, 8);
	glfwWindowHint(GLFW_BLUE_BITS, 8);
	glfwWindowHint(GLFW_ALPHA_BITS, 0);
	glfwWindowHint(GLFW_DEPTH_BITS, 24);
	glfwWindowHint(GLFW_STENCIL_BITS, 8);
	glfwWindowHint(GLFW_SAMPLES, 4); // 4x antialiasing
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); 
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);	
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); 

#ifdef _DEBUG
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
#endif

	GLFWwindow* window{ glfwCreateWindow(width, height, title.c_str(), NULL, NULL) };
	if (!window)
	{
		std::cout << "Failed to create window" << std::endl;
		glfwTerminate();
		return nullptr;
	}

	glfwMakeContextCurrent(window);
	glewExperimental = true; 
	std::cout << "GLFW window initialised" << std::endl;

	glfwSetWindowSizeCallback(window, &resize_window);

	GLenum err{ glewInit() };
	if (GLEW_OK != err)
	{
		auto errs = glewGetErrorString(err);
		std::cout << "Failed to initialise GLEW, Error: " << errs << std::endl;
		return nullptr;
	}

	std::cout << "GLEW initialised" << std::endl;
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

	ImGui::StyleColorsDark();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 460");

	std::cout << "IMGUI initialised" << std::endl;
	return window;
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
