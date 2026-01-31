#version 400

out vec4 fColor;

in vec2 vTexCoord;
uniform sampler2D u_Texture;
        
void main() {
    fColor = texture(u_Texture, vTexCoord);
}