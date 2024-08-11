#include "UI.h"
#include "./DefaultTextureUI/DefaultTextureUI.h"
#include "./Text/Text.h"
#include "./Button/Button.h"
#include "./Menus/MainMenu/MainMenu.h"
#include "../src/Time/Time.h"
// #include <string>

UI::UI() {
    m_ViewMatrix = glm::mat4(1.0f);
    m_ProjectionMatrix = glm::ortho(0.0f, 3.44f, 0.0f, 2.0f);
    // m_ProjectionMatrix = glm::ortho(0.f, 1920.f, 0.f, 1080.f, -1.0f, 1.0f);
    m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
    m_Open = false;
}

void UI::Destroy() {
    // delete m_DefaultTexture;
    delete m_Text;
    delete m_MainMenu;
}

void UI::CreateItems() {
    // for (int i = 0; i < 20; i++) {
    //     m_UIObjects.push_back( new DefaultTextureUI( glm::vec3(i * 0.172f, 0.0f, 0.0f), glm::vec3(1.0f), glm::vec4((float)(i % 2), 0.37f, 0.37f, 0.68f) ) );
    //     m_UIObjects.push_back( new DefaultTextureUI( glm::vec3(0.0f, i * 0.2f, 0.0f), glm::vec3(1.f), glm::vec4((float)(i % 2), 0.37f, 0.37f, 0.68f) ) );
    // }
    // m_UIObjects.push_back( new DefaultTextureUI( glm::vec3(2 * 0.172f, 0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec4((float)(1.f), 0.37f, 0.37f, 0.68f) ) );

    // m_DefaultTexture = new DefaultTextureUI( glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), glm::vec4(0.37f, 0.37f, 0.37f, 0.68f) );
    m_Text = new Text();
    // m_Button = new Button(m_Text, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec2(2.0f, 1.0f), glm::vec4(0.37f, 0.37f, 0.37f, 0.68f), glm::vec4(0.3, 0.7f, 0.9f, 1.0f));
    m_MainMenu = new MainMenu(m_Text, m_ProjectionMatrix);
}

void UI::Render() {
    // for (auto obj = m_UIObjects.cbegin(); obj != m_UIObjects.cend(); ++obj) {
    //     (*obj)->Render(m_ViewProjectionMatrix);
    // }
    // m_Button->Render(m_ProjectionMatrix);
    // m_DefaultTexture->Render();
    // m_Text->RenderText("This is a test", 1.f, 0.f, 0.005f, glm::vec4(0.3, 0.7f, 0.9f, 1.0f));
    std::string deltaTime = std::format("Delta Time: {:.4f}ms", Time::GetDeltaTime());
    std::string elapsedTime = std::format("Elapsed: {:.2f}s", Time::GetElapsedTime());
    std::string frameRate = std::format("FPS: {:.0f}", Time::GetFrameRate());
    m_Text->RenderText(deltaTime, 3.0f, 1.9f, 0.0005f, glm::vec4(1.0f, 0.7f, 0.9f, 1.0f));
    m_Text->RenderText(frameRate, 3.0f, 1.85f, 0.0005f, glm::vec4(1.0f, 0.7f, 0.9f, 1.0f));
    m_Text->RenderText(elapsedTime, 3.0f, 1.80f, 0.0005f, glm::vec4(1.0f, 0.7f, 0.9f, 1.0f));
    // m_MainMenu->Render();
}