#include "camera.h"
#include <glm/ext/quaternion_trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/euler_angles.hpp>

void Frustum::calculate(const glm::mat4& viewProjMat) {
    if (frozen) return;

    planes[0].x = viewProjMat[0].w + viewProjMat[0].x;
	planes[0].y = viewProjMat[1].w + viewProjMat[1].x;
	planes[0].z = viewProjMat[2].w + viewProjMat[2].x;
	planes[0].w = viewProjMat[3].w + viewProjMat[3].x;

	planes[1].x = viewProjMat[0].w - viewProjMat[0].x;
	planes[1].y = viewProjMat[1].w - viewProjMat[1].x;
	planes[1].z = viewProjMat[2].w - viewProjMat[2].x;
	planes[1].w = viewProjMat[3].w - viewProjMat[3].x;

	planes[2].x = viewProjMat[0].w - viewProjMat[0].y;
	planes[2].y = viewProjMat[1].w - viewProjMat[1].y;
	planes[2].z = viewProjMat[2].w - viewProjMat[2].y;
	planes[2].w = viewProjMat[3].w - viewProjMat[3].y;

	planes[3].x = viewProjMat[0].w + viewProjMat[0].y;
	planes[3].y = viewProjMat[1].w + viewProjMat[1].y;
	planes[3].z = viewProjMat[2].w + viewProjMat[2].y;
	planes[3].w = viewProjMat[3].w + viewProjMat[3].y;

	planes[4].x = viewProjMat[0].z;
	planes[4].y = viewProjMat[1].z;
	planes[4].z = viewProjMat[2].z;
	planes[4].w = viewProjMat[3].z;

    planes[5].x = viewProjMat[0].w - viewProjMat[0].z;
	planes[5].y = viewProjMat[1].w - viewProjMat[1].z;
	planes[5].z = viewProjMat[2].w - viewProjMat[2].z;
	planes[5].w = viewProjMat[3].w - viewProjMat[3].z;

	for (auto i = 0; i < 6; i++) {
		float length = sqrtf(planes[i].x * planes[i].x + planes[i].y * planes[i].y + planes[i].z * planes[i].z);
		planes[i] /= length;
    }
}

void Camera::updateProjMat() {
    viewportData.projMat = glm::perspective(glm::radians(fov), aspectRatio, nearZ, farZ);
    frustum.calculate(viewportData.projMat * viewportData.viewMat);
}

void Camera::updateViewMat() {
    glm::vec3 pos{ position };
    glm::vec3 rot{ rotation };

    glm::mat4 camRotationMatrix{ glm::yawPitchRoll(rot.y, rot.x, rot.z) };

    glm::vec3 camTarget{ glm::vec3{ camRotationMatrix * glm::vec4{ 0, 0, 1, 1.0f } } };
    camTarget += pos;

    glm::vec3 upDir{ glm::vec3{ camRotationMatrix * glm::vec4{ 0, -1, 0, 1.0f } } };

    viewportData.viewMat = glm::lookAtLH(pos, camTarget, upDir);

    glm::mat4 vecRotationMatrix{ glm::yawPitchRoll(rot.y, 0.0f, 0.0f) };

    vecForward = glm::vec3{ vecRotationMatrix * glm::vec4{ DEFAULT_FORWARD_VECTOR, 0.0f } };
    vecRight = glm::vec3{ vecRotationMatrix * glm::vec4{ DEFAULT_RIGHT_VECTOR, 0.0f } };

    frustum.calculate(viewportData.projMat * viewportData.viewMat);
}

Camera::Camera() {
    updateViewMat();
    updateProjMat();
}

Camera::Camera(unsigned int width, unsigned int height) {
    updateViewMat();
    aspectRatio = static_cast<float>(width) / static_cast<float>(height);
    updateProjMat();
}

glm::vec3 Camera::front() const {
    return vecForward;
}

glm::vec3 Camera::right() const {
    return vecRight;
}

void Camera::setPosition(const glm::vec3& pos) {
    position = pos;
    updateViewMat();
    // It didn't save us..
    //viewportData.viewMat[3] = glm::vec4{ position, 1.0f }; // Saves us from recalculating the entire view matrix unnecessarily every time the camera moves.
}

void Camera::addPosition(const glm::vec3& pos) {
    setPosition(position + pos);
}

void Camera::setRotation(const glm::vec3& rot) {
    rotation = rot;
    updateViewMat();
}

void Camera::addRotation(const glm::vec3& rot) {
    setRotation(rotation + rot);
}

void Camera::setFov(float fov) {
    this->fov = fov;
    updateProjMat();
}

void Camera::setAspectRatio(float aspect) {
    aspectRatio = aspect;
    updateProjMat();
}

void Camera::setNearZ(float nearZ) {
    this->nearZ = nearZ;
    updateProjMat();
}

void Camera::setFarZ(float farZ) {
    this->farZ = farZ;
    updateProjMat();
}
