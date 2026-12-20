#include "transform.h"
#include <glm/gtc/quaternion.hpp>
#include "logging.h"

glm::mat4 Transform::matrix() const {
	glm::mat4 transform{1.f};
	transform = glm::translate(transform, translate);
	transform = glm::rotate(transform, roll, {0.f, 0.f, 1.f});
	transform = glm::rotate(transform, pitch, {1.f, 0.f, 0.f});
	transform = glm::rotate(transform, yaw, {0.f, 1.f, 0.f});
	transform = glm::scale(transform, scale);
	return transform;
}

Transform transform_from_matrix(glm::mat4 matrix) {
	Transform trans;
	trans.translate = glm::vec3{matrix[3]};

	glm::vec3 col0{matrix[0]};
	glm::vec3 col1{matrix[1]};
	glm::vec3 col2{matrix[2]};
	trans.scale = {glm::length(col0), glm::length(col1), glm::length(glm::vec3{col2})};
	if (glm::determinant(glm::mat3{col0, col1, col2}) < 0.f) trans.scale.x *= -1.f;

	glm::mat3 rotmat{col0/trans.scale.x, col1/trans.scale.y, col2/trans.scale.z};
	glm::vec3 rotvec = glm::eulerAngles(glm::quat_cast(rotmat));
	trans.pitch = rotvec.x;
	trans.yaw = rotvec.y;
	trans.roll = rotvec.z;
	
	log_message(LogLevel::info, std::format("scale: {:.2f}, {:.2f}, {:.2f}", trans.scale.x, trans.scale.y, trans.scale.z));

	return trans;
}
