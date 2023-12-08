// #pragma once
// #include <glad/glad.h>
// #include <glm/glm.hpp>
// #include <map>

// #include "./src/Shaders/Shader.h"

// struct Character {
//     unsigned int TextureID; // ID handle of the glyph texture
//     glm::ivec2   Size;      // Size of glyph
//     glm::ivec2   Bearing;   // Offset from baseline to left/top of glyph
//     unsigned int Advance;   // Horizontal offset to advance to next glyph
// };

// class MyTest {
// public:
//     MyTest();

//     void RenderText(std::string text, float x, float y, float scale, glm::vec3 color);

//     unsigned int GetVAO() { return m_VAO; }
//     unsigned int GetVBO() { return m_VBO; }

//     unsigned int m_VAO, m_VBO;
//     std::map<GLchar, Character> m_Characters;
//     Shader* m_Shader;
// };