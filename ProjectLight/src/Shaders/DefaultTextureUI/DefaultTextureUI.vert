#version 400
        
layout(location = 0) in vec3 a_position;

uniform mat4 MVP;
uniform vec4 a_color;
uniform vec3 a_transform;

out vec4 vColor;
        
void main() {
    gl_Position = MVP * vec4(a_position.x + a_transform.x, a_position.y + a_transform.y, a_position.z + a_transform.z, 1.0f);
    // gl_Position = vec4(a_position.x, a_position.y, a_position.z, 1.0f);

    vColor = a_color;
}