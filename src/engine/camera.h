#pragma once

#define DEFAULT_FORWARD_VECTOR glm::vec3{ 0, 0, -1 }
#define DEFAULT_RIGHT_VECTOR glm::vec3{ -1, 0, 0 }

struct ViewportData {
	glm::mat4x4 viewMat{};
	glm::mat4x4 projMat{};

	inline bool operator==(const ViewportData& other) const {
		return viewMat == other.viewMat && projMat == other.projMat;
	}
};

struct Frustum {
	bool frozen{ false };
	alignas(16) glm::vec4 planes[6]{};

	void calculate(const glm::mat4& viewProjMat);
};

class Camera {
public:
    glm::vec3 position{ 0, 0, 0 };
    glm::vec3 rotation{ 0, 0, 0 };
    float fov{ 70 };
    float aspectRatio{ 16.0f/9.0f };
    float nearZ{ 0.1f };
    float farZ{ 100000 };
	Frustum frustum{};

private:
    ViewportData viewportData{};
	glm::vec3 vecForward{ 0, 0, 1 };
	glm::vec3 vecRight{ 1, 0, 0 };
	void updateProjMat();
	void updateViewMat();

public:
	Camera();
	Camera(unsigned int width, unsigned int height);

    glm::vec3 front() const;
    glm::vec3 right() const;
	inline glm::mat4 viewMatrix() const { return viewportData.viewMat; }
	inline glm::mat4 projMatrix() const { return viewportData.projMat; }
	inline ViewportData getViewportData() const { return viewportData; }

	void setPosition(const glm::vec3& pos);
	void addPosition(const glm::vec3& pos);
	void setRotation(const glm::vec3& rot);
	void addRotation(const glm::vec3& rot);
	void setFov(float fov);
	void setAspectRatio(float aspect);
	void setNearZ(float nearZ);
	void setFarZ(float farZ);
};
