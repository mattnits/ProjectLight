#pragma once

struct GLFWwindow;

class ProjectWindow {
public:
    GLFWwindow* m_Window;
    ProjectWindow();
    ~ProjectWindow();
    void Create(int height, int width, bool fullscreen = false);
    void Update();
    void GoFullscreen();

    inline virtual void* GetWindow() const { return m_Window; }
};

