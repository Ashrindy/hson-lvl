#version 460 core
layout(location = 0) out vec4 FragColor;

layout(location = 0) in vec3 fragPos;
layout(location = 2) in vec4 inColor;

void main() {
    FragColor = inColor;
}
