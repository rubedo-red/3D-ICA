#include "scene.h"

size_t Scene::add_model_instance(Model& model, const Transform& transform) {
	auto instance = model.instance();
	instance.root.transform = transform;
	model_instances.push_back(instance);
	return model_instances.size()-1;
}
