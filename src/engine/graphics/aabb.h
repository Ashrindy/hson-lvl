#pragma once

struct AABB {
    glm::vec3 min{};
    glm::vec3 max{};
    glm::vec3 transformedMin{};
    glm::vec3 transformedMax{};

    void calc(void* vertices, size_t count, int stride, int positionOffset);
    void transform(const glm::mat4x4& worldMatrix);
};
