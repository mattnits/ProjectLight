#pragma once
#include <glm/gtc/matrix_transform.hpp>

class DefaultTextureUI;
class Button;
class Text;

class MainMenu {
    public:
        MainMenu(Text* text, glm::mat4 projectionMatrix);
        ~MainMenu();

        void Render();

    private:
        glm::mat4 m_ProjectionMatrix;
        DefaultTextureUI* m_Background;
        Button* m_Start;      
        Text* m_Text;
};