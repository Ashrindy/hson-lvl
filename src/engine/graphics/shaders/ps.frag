#version 460 core
layout(location = 0) out vec4 FragColor;

layout(location = 0) in vec3 fragPos;

void main() {
    FragColor = vec4(fragPos / 100, 1.0);
}
