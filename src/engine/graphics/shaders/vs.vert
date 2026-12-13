#version 460 core
layout(location = 0) in vec3 pos;
layout(location = 1) in vec2 uv;

layout(location = 0) out vec3 fragPos;
layout(location = 1) out vec2 outUv;
layout(location = 2) out vec4 outColor;

layout(std140, binding = 0) uniform mainCbuffer {
    mat4 view;
    mat4 projection;
};

layout(push_constant) uniform modelParam {
    mat4 world;
};

void main() {
    vec4 worldPos = world * vec4(pos, 1.0);
    gl_Position = projection * view * worldPos;
    fragPos = worldPos.xyz;
    outUv = uv;
    outColor = vec4(1.0, 1.0, 1.0, 1.0);
}
