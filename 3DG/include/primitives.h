#pragma once
#include <vector>
#include "mesh.h"

inline GLuint default_texture{0};
inline GLuint default_normal_map{0};

void create_default_texture();

ModelNode cube_primitive_root();
std::vector<Mesh> cube_primitive_meshes();

static constexpr glm::vec3 primitive_colors[] = {
	{1.f, 0.f, 0.f},
	{0.f, 1.f, 0.f},
	{0.f, 0.f, 1.f},
	{1.f, 1.f, 0.f},
	{1.f, 0.f, 1.f},
	{0.f, 1.f, 1.f},
	{1.f, 1.f, 1.f},
	{0.f, 0.f, 0.f}
};

static constexpr GLfloat cube_verts[] = {
	-1.f, 1.f, 1.f,
	1.f, 1.f, 1.f,
	-1.f, -1.f, 1.f,
	1.f, -1.f, 1.f,

	-1.f, 1.f, -1.f,
	1.f, 1.f, -1.f,
	-1.f, -1.f, -1.f,
	1.f, -1.f, -1.f,
};

static constexpr VertexData cube_data[] = {
	{-0.5f, -0.5f, -0.5f, 0.f, 0.f, -0.5f, 0.f,  0.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 
	{0.5f,  -0.5f, -0.5f, 0.f, 0.f, -0.5f, 1.0f, 0.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 
	{0.5f,  0.5f,  -0.5f, 0.f, 0.f, -0.5f, 1.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 
	{-0.5f, 0.5f,  -0.5f, 0.f, 0.f, -0.5f, 0.f,  1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{-0.5f, -0.5f,  0.5f, 0.f, 0.f, 0.5f,  0.f,  0.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{0.5f,  -0.5f,  0.5f, 0.f, 0.f, 0.5f,  1.0f, 0.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 
	{0.5f,  0.5f,   0.5f, 0.f, 0.f, 0.5f,  1.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 
	{-0.5f, 0.5f,   0.5f, 0.f, 0.f, 0.5f,  0.f,  1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},

	{-0.5f, 0.5f,  -0.5f, -0.5f, 0.f, 0.f, 0.0f, 0.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{-0.5f, -0.5f, -0.5f, -0.5f, 0.f, 0.f, 1.0f, 0.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{-0.5f, -0.5f, 0.5f,  -0.5f, 0.f, 0.f, 1.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{-0.5f, 0.5f,  0.5f,  -0.5f, 0.f, 0.f, 0.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{0.5f,  -0.5f, -0.5f, 0.5f,  0.f, 0.f, 0.0f, 0.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 
	{0.5f,  0.5f,  -0.5f, 0.5f,  0.f, 0.f, 1.0f, 0.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 
	{0.5f,  0.5f,  0.5f,  0.5f,  0.f, 0.f, 1.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 
	{0.5f,  -0.5f, 0.5f,  0.5f,  0.f, 0.f, 0.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 

	{-0.5f, -0.5f, -0.5f, 0.0f, -0.5f, 0.0f, 0.f,  0.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{0.5f,  -0.5f, -0.5f, 0.0f, -0.5f, 0.0f, 1.0f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 
	{0.5f,  -0.5f, 0.5f,  0.0f, -0.5f, 0.0f, 1.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}, 
	{-0.5f, -0.5f, 0.5f,  0.0f, -0.5f, 0.0f, 0.f,  1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{0.5f,  0.5f,  -0.5f, 0.0f, 0.5f,  0.0f, 0.f,  0.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{-0.5f, 0.5f,  -0.5f, 0.0f, 0.5f,  0.0f, 1.0f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{-0.5f, 0.5f,  0.5f,  0.0f, 0.5f,  0.0f, 1.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
	{0.5f,  0.5f,  0.5f,  0.0f, 0.5f,  0.0f, 0.f,  1.0f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f},
};

static constexpr GLuint cube_indices[] = {
        0,  3,  2,
        2,  1,  0,
        4,  5,  6,
        6,  7,  4,
        11, 8,  9,
        9,  10, 11,
        12, 13, 14,
        14, 15, 12,
        16, 17, 18,
        18, 19, 16,
        20, 21, 22,
        22, 23, 20
};
