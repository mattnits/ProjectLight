#pragma once
#include <map>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

class Shader;
class VertexArray;

struct Character {
    unsigned int m_TextureID; // ID handle of the glyph texture
    glm::ivec2   m_Size;      // Size of glyph
    glm::ivec2   m_Bearing;   // Offset from baseline to left/top of glyph
    unsigned int m_Advance;   // Horizontal offset to advance to next glyph
};

class Text {
    public:
        Text();

        void Render(std::string text, float x, float y, float scale, glm::vec4 color);

    private:
        std::map<GLchar, Character> Characters;
        
        // float m_XPos;
        // float m_yPos;
        // float m_Scale;
        // glm::vec3 m_Size;
        // glm::vec4 m_Color;

        Shader* m_Shader;
        unsigned int m_VAO, m_VBO;
        std::string m_Text;
};