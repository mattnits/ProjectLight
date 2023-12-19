#pragma once
#include <chrono>
#include <iostream>

using Milliseconds = std::chrono::milliseconds;
using HighResClock = std::chrono::high_resolution_clock;
using TimePoint = std::chrono::time_point<HighResClock>;
class Time {
    
    public:
        static void Update();

        static double GetDeltaTime();
        static double GetElapsedTime();
        static uint64_t GetTimeFrame();
        static double GetFrameRate();
    private:
        static TimePoint m_StartTime;
        static TimePoint m_CurrentTime;
        static double m_DeltaTime;
        static double m_ElapsedTime;
        static double m_ElapsedUnscaledTime;
        static uint64_t m_TimeFrame;
        static float m_TimeScale;
        static double m_FrameRate;
};