#pragma once
#include <memory>
class ProjectWindow;

class App {
public:
    App();
    ~App();

    void Run();
    void Update();
    void Shutdown();
    bool IsRunning() { return m_isGameRunning; };

    static void OnShutdown();
private:
    static bool m_isGameRunning;
    double runningTime;
    
    class ProjectWindow* m_Screen;
};