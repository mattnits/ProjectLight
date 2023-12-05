#include <GLFW/glfw3.h>

#include "App.h"
#include "./Events/Events.h"
#include "./Window/ProjectWindow.h"
#include "./Logs/Logs.h"
#include "../Utils/Utils.cpp"
#include "./Time/Time.h"

// The core of the engine
// All aspects of the engine go through here
// This is also where the main game loop happens

// Initialize all parts of the engine
App::App() :
    runningTime(0.f),
    m_isGameRunning(false),
    accumulateTime(0.f)
{

    m_Screen = new ProjectWindow();
    m_Time.reset(new Time());
    
    EventSystem::CreateQueue();

    Logs::CreateLog("Engine starting...", Warning);
    // intervalTime = 1.0 / 300; // The 300 is the max frames. See .h file for more (NOT USED)

    m_Screen->Create(1920, 1080, false); // TODO: This will be changes when config files are made
}

App::~App() {
    Logs::CreateLog("Engine stopped successfully!", Info);
    delete m_Screen;
    EventSystem::DeleteQueue();
}

// Starts the game loop
void App::Run() {
    if (m_isGameRunning) {
        Logs::CreateLog("Engine already running", Error);
        return;
    }
    m_isGameRunning = true;
    Logs::CreateLog("Engine started successfully!", Info);
    while (m_isGameRunning) {
        Update();
    }
    Shutdown();
}

void App::Update() {
    std::string s = "Delta: " + std::to_string(m_Time->GetDeltaTime()) + " Elapsed: " + std::to_string(m_Time->GetElapsedTime()) + " FrameRate: " + std::to_string(m_Time->GetFrameRate());
    // Logs::CreateLog(s.c_str(), Info);

    m_Time->Update();
    accumulateTime += m_Time->GetDeltaTime();

    // Update time for all other classes (Ex. Events, audio, render, etc)
    // Maybe pass event to every update and then have a poll function in event that takes a component to check whether there is an event for that component
    EventSystem::Poll();
    CheckForEvent();
    if (m_isGameRunning) {
        m_Screen->Update();
    }
    EventSystem::ClearCurrentValue();
}

// Stops all parts of the engine
void App::Shutdown() {
    Logs::CreateLog("Shutting down engine...", Info);
}

void App::CheckForEvent() {
    if (!EventSystem::CurrentValue.Action || EventSystem::CurrentValue.Address != ADDRESS_APPLICATION) return;

    if (EventSystem::CurrentValue.Action == ACTION_OPEN_SHUTDOWN) { m_isGameRunning = false; }
}