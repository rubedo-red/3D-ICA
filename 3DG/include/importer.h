#pragma once


#include "stb/stb_image.h"
#include "mesh.h"

#include <filesystem>

Model import_model(const std::string& file);

// caller is resposible for ownership of returned texture
GLuint texture_from_ai(const aiScene *scene, std::filesystem::path texture_path, std::filesystem::path parent_path, bool use_srgb=true);

ModelNode convert_ai_node(aiNode *node, std::vector<Mesh>& unique_meshes);

struct Image {
	~Image();
	size_t width{0};
	size_t height{0};
	uint8_t* data{nullptr};
};

Image load_image(const std::string& path);
