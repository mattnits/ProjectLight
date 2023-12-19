#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include <memory>

class Shader;
class VertexArray;
class DefaultTextureUI;
class Text;

class Button {
    public:
        Button(Text* text, glm::vec3 position, glm::vec2 size, glm::vec4 ButtonColor, glm::vec4 FontColor);
        ~Button();

        void Render(glm::mat4 mvp);
        
        glm::vec3 GetPosition() { return m_Position; }
       
    private:
        DefaultTextureUI* m_Button;
        Text* m_Text;
        
        glm::vec3 m_Position;
        glm::vec2 m_Size;
        glm::vec4 m_ButtonColor;
        glm::vec4 m_FontColor;
};
