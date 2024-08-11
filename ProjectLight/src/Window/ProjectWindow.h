#pragma once

struct GLFWwindow;
class UI;
class World;

#include "src/Events/ApplicationEvents.h"
#include "src/Events/KeyEvents.h"
#include <memory>
#include <functional>
#include <string>

#define BIND_EVENT_FN(x) std::bind(&ProjectWindow::x, this, std::placeholders::_1)

class ProjectWindow {
    public:
        ProjectWindow();
        ~ProjectWindow();
        void Init(int height, int width, bool fullscreen = false);
        void Update();
        void GoFullscreen();
        void OnEvent(Event& e);

        inline virtual void* GetWindow() const { return m_Window; }
    private:
        void CreateWorldObjects();
        bool OnWindowClose(WindowCloseEvent& e);
        bool OnWindowResize(WindowResizeEvent& e);
        bool OnHandleKeypress(KeyPressedEvent& e);

        GLFWwindow* m_Window;
        std::unique_ptr<UI> m_UI;

        struct WindowData {
            std::string Title;
            unsigned int Width, Height;
			bool VSync;

            std::function<void(Event&)> EventCallback;
        };

        WindowData m_WindowData;
};
