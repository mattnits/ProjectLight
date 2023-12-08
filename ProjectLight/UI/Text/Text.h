#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <map>
#include <string>

class Shader;

struct Character {
    unsigned int m_TextureID; // ID handle of the glyph texture
    glm::ivec2   m_Size;      // Size of glyph
    glm::ivec2   m_Bearing;   // Offset from baseline to left/top of glyph
    unsigned int m_Advance;   // Horizontal offset to advance to next glyph
};

class Text {
    public:
        Text();
        ~Text();

        void RenderText(std::string text, float x, float y, float scale, glm::vec4 color);
    private:
        std::map<GLchar, Character> m_Characters;
        Shader* m_Shader;
        unsigned int m_VAO, m_VBO;
};