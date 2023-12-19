#include "Time.h"

TimePoint Time::m_StartTime = HighResClock::now();
TimePoint Time::m_CurrentTime = HighResClock::now();
double Time::m_DeltaTime = 0.0;
double Time::m_ElapsedTime = 0.0;
double Time::m_ElapsedUnscaledTime = 0.0;
uint64_t Time::m_TimeFrame = 0.0;
float Time::m_TimeScale = 5.0f;
double Time::m_FrameRate = 0.0;


void Time::Update() {
    ++m_TimeFrame;
    m_DeltaTime = 0.0;
  
    TimePoint newTime = HighResClock::now();
    Milliseconds delta = std::chrono::duration_cast<Milliseconds>(newTime - m_CurrentTime);
    Milliseconds elapse = std::chrono::duration_cast<Milliseconds>(newTime - m_StartTime);

    m_CurrentTime = newTime;
    m_DeltaTime = delta.count();
    m_ElapsedTime += delta.count();
    m_ElapsedUnscaledTime = elapse.count() * 0.001;
    m_FrameRate = 1000 / m_DeltaTime;
}

double Time::GetDeltaTime()     { return m_DeltaTime; }
double Time::GetElapsedTime()   { return m_ElapsedTime * 0.001; }
double Time::GetFrameRate()     { return m_FrameRate; }
uint64_t Time::GetTimeFrame()   { return m_TimeFrame; }