#include "mesh.h"

Mesh::Mesh(const std::vector<VertexData>& verts, const std::vector<GLuint>& indices, const std::vector<SubmeshInfo>& sms) {
	create_buffers(verts.data(), verts.size(), indices.data(), indices.size());
	submeshes = sms;
}

Mesh::Mesh(const VertexData* verts, const GLsizei vert_count, const GLuint* indices, const GLsizei index_count, const std::vector<SubmeshInfo>& sms) {
	create_buffers(verts, vert_count, indices, index_count);
	submeshes = sms;
}

Mesh::Mesh(Mesh&& other) {
	VBO = other.VBO;
	EBO = other.EBO;
	VAO = other.VAO;
	other.VBO = 0;
	other.VAO = 0;
	other.EBO = 0;
}

Mesh& Mesh::operator=(Mesh&& other) {
	if (this == &other)
		return *this;
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteVertexArrays(1, &VAO);
	VBO = other.VBO;
	EBO = other.EBO;
	VAO = other.VAO;
	other.VBO = 0;
	other.VAO = 0;
	other.EBO = 0;
	for (auto& sm: submeshes) {
		glDeleteTextures(3, &sm.material.diffuse_texture);
	}
	submeshes = other.submeshes;
	for (auto& sm: other.submeshes) {
		sm.material.diffuse_texture = 0;
		sm.material.specular_texture = 0;
		sm.material.normal_texture = 0;
	}
	return *this;
}

Mesh::~Mesh() {
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteVertexArrays(1, &VAO);
	for (auto& sm: submeshes) {
		glDeleteTextures(3, &sm.material.diffuse_texture);
	}
}

MeshInstance Mesh::instance() {
	return {
		.mesh = this,
	};
}

void Mesh::create_buffers(
	const VertexData *verts, const size_t num_verts, 
	const GLuint *indices, const size_t num_indices
) {
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, num_verts*sizeof(VertexData), verts, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, num_indices*sizeof(GLuint), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)(sizeof(GLfloat)*3));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)(sizeof(GLfloat)*6));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)(sizeof(GLfloat)*8));
	glEnableVertexAttribArray(3);
	glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)(sizeof(GLfloat)*11));
	glEnableVertexAttribArray(4);

	glBindVertexArray(0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}
