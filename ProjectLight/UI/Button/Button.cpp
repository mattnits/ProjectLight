#include <glad/glad.h>
#include "Button.h"
#include "../DefaultTextureUI/DefaultTextureUI.h"
#include "../Text/Text.h"
#include <vector>
#include <iostream>

Button::Button(Text* text, glm::vec3 position, glm::vec2 size, glm::vec4 ButtonColor, glm::vec4 FontColor) {
	m_Size = size;
    m_ButtonColor = ButtonColor;
    m_FontColor = FontColor;
    m_Position = position;
    m_Text = text;
    m_Button = new DefaultTextureUI(position, size, ButtonColor);
}

Button::~Button() {
    delete m_Button;
    delete m_Text;
}

void Button::Render(glm::mat4 mvp) {
    m_Button->Render(mvp);
    m_Text->RenderText("Button", m_Position.x, m_Position.y, 0.002, m_FontColor);
}