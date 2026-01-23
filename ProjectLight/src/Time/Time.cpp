#include <GLFW/glfw3.h>
#include "Time.h"

float Time::m_StartTime = 0.0f;
float Time::m_LastFrameTime = 0.0f;
float Time::m_DeltaTime = 0.0;
float Time::m_ElapsedTime = 0.0;
uint64_t Time::m_TimeFrame = 0.0;
float Time::m_FrameRate = 0.0;

void Time::Update() {
    ++m_TimeFrame;
    m_DeltaTime = 0.0;
  
    float newTime = (float)glfwGetTime();
    float delta = newTime - m_LastFrameTime;
    float elapse = newTime - m_StartTime;

    m_LastFrameTime = newTime;
    m_DeltaTime = delta;
    m_ElapsedTime = elapse;
    m_FrameRate = 1 / m_DeltaTime;

}

float Time::GetDeltaTime()     { return m_DeltaTime; }
float Time::GetElapsedTime()   { return m_ElapsedTime; }
float Time::GetFrameRate()     { return m_FrameRate; }
uint64_t Time::GetTimeFrame()   { return m_TimeFrame; }