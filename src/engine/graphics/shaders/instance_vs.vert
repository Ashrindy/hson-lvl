#version 460 core
layout(location = 0) in vec3 pos;
layout(location = 1) in vec2 uv;

layout(location = 0) out vec3 fragPos;
layout(location = 1) out vec2 outUv;
layout(location = 2) out vec4 outColor;

layout(location = 2) in vec4 inWorldCol0;
layout(location = 3) in vec4 inWorldCol1;
layout(location = 4) in vec4 inWorldCol2;
layout(location = 5) in vec4 inWorldCol3;
layout(location = 6) in vec4 inColor;

layout(std140, binding = 0) uniform mainCbuffer {
    mat4 view;
    mat4 projection;
};

void main() {
    mat4 world = mat4(inWorldCol0,
                      inWorldCol1,
                      inWorldCol2,
                      inWorldCol3);
    vec4 worldPos = world * vec4(pos, 1.0);
    gl_Position = projection * view * worldPos;
    fragPos = worldPos.xyz;
    outUv = uv;
    outColor = inColor;
}
