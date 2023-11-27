#pragma once
#include <memory>
class ProjectWindow;
class Time;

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
    
    class ProjectWindow* m_Screen;
    std::unique_ptr<Time> m_Time;
};