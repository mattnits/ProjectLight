#version 400
        
in vec2 TexCoord;
uniform sampler2D myTexture;
out vec4 fColor;
        
void main() {
    fColor = texture(myTexture, TexCoord);
}