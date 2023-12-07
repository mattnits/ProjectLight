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
        Text(std::string text, float x, float y, float scale, glm::vec4 color);

        void Render(glm::mat4 mvp);

    private:
        std::map<GLchar, Character> Characters;
        void SetVertexArray();
        void SetShaders();
        
        float m_XPos;
        float m_yPos;
        float m_Scale;
        glm::vec3 m_Size;
        glm::vec4 m_Color;

        Shader* m_Shader;
        unsigned int m_VAO, m_VBO, m_EBO;
        std::string m_Text;
};