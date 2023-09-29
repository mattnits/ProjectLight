#pragma once

class ProjectWindow;

class App {
public:
    App();
    ~App();

    void Run();
    void Update();
    void Shutdown();
    void CheckForEvent();
    bool IsRunning() { return m_isGameRunning; };

    //class Time Clock;
private:
    bool m_isGameRunning;
    double runningTime;
    double accumulateTime;
    
    class ProjectWindow* Screen;
};