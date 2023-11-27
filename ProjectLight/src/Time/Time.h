#pragma once
#include <chrono>
#include <iostream>

using Milliseconds = std::chrono::milliseconds;
using HighResClock = std::chrono::high_resolution_clock;
class Time {
    using TimePoint = std::chrono::time_point<HighResClock>;

    TimePoint startTime;
    TimePoint currentTime;
    double deltaTime;
    double elapsedTime;
    double elapsedUnscaledTime;
    uint64_t timeFrame;
    float timeScale;
    double frameRate;

public:
    Time();

    void Update();

    double GetDeltaTime() const;
    double GetElapsedTime() const;
    uint64_t GetTimeFrame() const;
    double GetFrameRate() const;
};