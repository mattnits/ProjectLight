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
        void init(int height, int width, bool fullscreen = false);
        void update();
        void goFullscreen();
        void onEvent(Event& e);

        inline virtual void* getWindow() const { return m_Window; }
    private:
        void createWorldObjects();
        bool onWindowClose(WindowCloseEvent& e);
        bool onWindowResize(WindowResizeEvent& e);
        bool onHandleKeypress(KeyPressedEvent& e);

        GLFWwindow* m_Window;
        std::unique_ptr<UI> m_UI;
        std::unique_ptr<World> m_World;

        struct WindowData {
            std::string Title;
            unsigned int Width, Height;
			bool VSync;

            std::function<void(Event&)> EventCallback;
        };

        WindowData m_WindowData;
};
