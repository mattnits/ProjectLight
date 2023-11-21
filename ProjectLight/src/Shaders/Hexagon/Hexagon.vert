#version 400
        
layout(location = 0) in vec3 a_position;
layout(location = 1) in vec4 a_color;

out vec4 vColor;

uniform mat4 MVP;
        
void main() {
    gl_Position = MVP * vec4(a_position, 1.0f);
    vColor = a_color;
}