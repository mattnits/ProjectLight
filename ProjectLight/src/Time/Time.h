#pragma once
#include <chrono>
#include <iostream>

using Milliseconds = std::chrono::milliseconds;
using HighResClock = std::chrono::high_resolution_clock;
using TimePoint = std::chrono::time_point<HighResClock>;
class Time {
    
    public:
        static void Update();

        static float GetDeltaTime();
        static float GetElapsedTime();
        static uint64_t GetTimeFrame();
        static float GetFrameRate();
    private:
        static float m_StartTime;
        static float m_LastFrameTime;
        static float m_DeltaTime;
        static float m_ElapsedTime;
        static float m_ElapsedUnscaledTime;
        static uint64_t m_TimeFrame;
        static float m_FrameRate;
};