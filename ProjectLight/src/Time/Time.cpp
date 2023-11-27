#include "Time.h"

Time::Time()
    : startTime(HighResClock::now()),
      currentTime{HighResClock::now()},
      deltaTime{},
      elapsedTime(0),
      elapsedUnscaledTime(0),
      timeFrame{0},
      timeScale(5) {

}

void Time::Update() {
    ++timeFrame;
    deltaTime = 0.0;
  
    TimePoint newTime = HighResClock::now();
    Milliseconds delta = std::chrono::duration_cast<Milliseconds>(newTime - currentTime);
    Milliseconds elapse = std::chrono::duration_cast<Milliseconds>(newTime - startTime);

    currentTime = newTime;
    deltaTime = delta.count();
    elapsedTime += delta.count();
    elapsedUnscaledTime = elapse.count() * 0.001;
    frameRate = 1000 / deltaTime;
}

double Time::GetDeltaTime()     const { return deltaTime; }
double Time::GetElapsedTime()   const { return elapsedTime * 0.001; }
double Time::GetFrameRate()     const { return frameRate; }
uint64_t Time::GetTimeFrame()   const { return timeFrame; }