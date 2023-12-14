#include "UI.h"
#include "./DefaultTextureUI/DefaultTextureUI.h"
#include "./Text/Text.h"

UI::UI() {
    m_ViewMatrix = glm::mat4(1.0f);
    m_ProjectionMatrix = glm::ortho(-1.77f, 1.77f, -1.0f, 1.0f, -1.0f, 1.0f);
    // m_ProjectionMatrix = glm::ortho(0.f, 1920.f, 0.f, 1080.f, -1.0f, 1.0f);
    m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
    m_Open = false;
}

void UI::Destroy() {
    delete m_DefaultTexture;
    // delete m_Text;
}

void UI::CreateItems() {
    // m_UIObjects.push_back( new DefaultTextureUI( glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec4(0.37f, 0.37f, 0.37f, 0.68f) ) );
    m_DefaultTexture = new DefaultTextureUI( glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec4(0.37f, 0.37f, 0.37f, 0.68f) );
    // m_Text = new Text();

}

void UI::Render() {
    // for (auto obj = m_UIObjects.cbegin(); obj != m_UIObjects.cend(); ++obj) {
    //     (*obj)->Render(m_ViewProjectionMatrix);
    // }
    // m_Text->RenderText("This is a test", 200.f, 200.f, 1.0f, glm::vec4(0.3, 0.7f, 0.9f, 1.0f));
    // m_Text->RenderText("This is another test", 400.f, 400.f, 1.0f, glm::vec4(0.8, 0.7f, 0.9f, 1.0f));
    m_DefaultTexture->Render(m_ProjectionMatrix);
}