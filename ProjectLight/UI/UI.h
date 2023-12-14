#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

class DefaultTextureUI;
class Text;

class UI {
    public:
        UI();

        void Destroy();
        void CreateItems();
        void Render();

        float GetScaleFactor() { return m_ScaleFactor; }
    private:
		glm::mat4 m_ProjectionMatrix;
		glm::mat4 m_ViewMatrix;
		glm::mat4 m_ViewProjectionMatrix;
        bool m_Open;
        float m_ScaleFactor;

        std::vector<DefaultTextureUI*> m_UIObjects;
        DefaultTextureUI* m_DefaultTexture;
        Text* m_Text;
};