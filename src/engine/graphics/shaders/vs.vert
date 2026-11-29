#version 460 core
layout(location = 0) in vec3 pos;
layout(location = 0) out vec3 fragPos;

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
}
