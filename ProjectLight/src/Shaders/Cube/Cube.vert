#version 400

layout(location = 0) in vec3 a_position;
layout(location = 1) in float a_faceIndex;
layout(location = 2) in vec2 a_corner;

uniform mat4 MVP;
uniform vec3 a_transform;
uniform vec4 u_FaceUVs[6];

out vec2 vTexCoord;

void main() {
    gl_Position = MVP * vec4(a_position + a_transform, 1.0f);

    int faceIdx = int(a_faceIndex);
    vec4 uv = u_FaceUVs[faceIdx];
    vTexCoord = mix(uv.xy, uv.zw, a_corner);
}