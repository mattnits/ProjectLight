#include "./MainMenu.h"
#include "../../DefaultTextureUI/DefaultTextureUI.h"
#include "../../Text/Text.h"
#include "../../Button/Button.h"

MainMenu::MainMenu(Text* text, glm::mat4 projectionMatrix) {
    m_Background = new DefaultTextureUI(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec2(20.0f, 10.0f), glm::vec4(0.62f, 0.62f, 0.62f, 0.9f));
    // m_Start = new Button(m_Text, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec2(2.0f, 1.0f), glm::vec4(0.37f, 0.37f, 0.37f, 0.68f), glm::vec4(0.3, 0.7f, 0.9f, 1.0f));
    m_Text = text;
    m_ProjectionMatrix = projectionMatrix;
}

MainMenu::~MainMenu() {
    delete m_Background;
    delete m_Start;
    // delete m_Text;
}

void MainMenu::Render() {
    m_Background->Render(m_ProjectionMatrix);
    m_Text->RenderText("Hexagon", 1.3f, 1.6f, 0.005f, glm::vec4(0.3, 0.7f, 0.9f, 1.0f));
    // m_Start->Render(m_ProjectionMatrix);
}