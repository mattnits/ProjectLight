#version 400
        
layout(location = 0) in vec3 a_position;
layout (location = 1) in vec2 a_texCoord;

uniform mat4 MVP;
uniform vec3 a_transform;

out vec4 vColor;
out vec2 TexCoord;
        
void main() {
    gl_Position = MVP * vec4(a_position.x + a_transform.x, a_position.y + a_transform.y, a_position.z + a_transform.z, 1.0f);
    TexCoord = a_texCoord;
}