#include "aabb.h"
#include <limits>

void AABB::calc(void* vertices, size_t count, int stride, int positionOffset) {
    min = glm::vec3(std::numeric_limits<float>::max());
    max = glm::vec3(std::numeric_limits<float>::lowest());

    for (int i = 0; i < count; i++) {
        glm::vec3* pos = (glm::vec3*)((int64_t)vertices + (i * stride) + positionOffset);
        min = glm::min(min, *pos);
        max = glm::max(max, *pos);
    }

    transformedMin = min;
    transformedMax = max;
}

void AABB::transform(const glm::mat4x4& worldMatrix) {
    for (int i = 0; i < 8; ++i) {
        glm::vec3 corner(
            (i & 1) ? max.x : min.x,
            (i & 2) ? max.y : min.y,
            (i & 4) ? max.z : min.z
        );

        glm::vec3 transformed =
            glm::vec3(worldMatrix * glm::vec4(corner, 1.0f));

        transformedMin = glm::min(min, transformed);
        transformedMax = glm::max(max, transformed);
    }
}
