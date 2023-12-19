#pragma once

struct GLFWwindow;
class World;
class UI;
#include <memory>

class ProjectWindow {
    public:
        ProjectWindow();
        ~ProjectWindow();
        void Create(int height, int width, bool fullscreen = false);
        void Update();
        void GoFullscreen();

        inline virtual void* GetWindow() const { return m_Window; }
    private:
        GLFWwindow* m_Window;
        std::unique_ptr<World> m_World;
        std::unique_ptr<UI> m_UI;
};

void UpdateWindowSize(GLFWwindow* window, int width, int height);
