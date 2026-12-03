#include "scene.h"

size_t Scene::add_mesh_instance(Mesh& mesh, const Transform& transform) {
	auto instance = mesh.instance();
	instance.transform = transform;
	mesh_instances.push_back(instance);
	return mesh_instances.size()-1;
}
