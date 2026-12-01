#version 460 core
layout(location = 0) out vec4 FragColor;

layout(location = 1) in vec2 uv;

layout(set = 0, binding = 1) uniform texture2D sTexture;
layout(set = 0, binding = 2) uniform sampler sSampler;

void main() {
    FragColor = texture(sampler2D(sTexture, sSampler), uv);
}
