#pragma once

struct GLFWwindow;
class World;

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
};

