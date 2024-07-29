#include <GLFW/glfw3.h>

#include "App.h"
#include "./Events/Events.h"
#include "./Window/ProjectWindow.h"
#include "./Logs/Logs.h"
#include "../Utils/Utils.cpp"

// The core of the engine
// All aspects of the engine go through here
// This is also where the main game loop happens

// Initialize all parts of the engine
bool App::m_isGameRunning = false;

App::App() : runningTime(0.f) {
    m_Screen = new ProjectWindow();

    Logs::CreateLog("Engine starting...", Warning);
    // intervalTime = 1.0 / 300; // The 300 is the max frames. See .h file for more (NOT USED)

    m_Screen->Init(1920, 1080, false); // TODO: This will be changes when config files are made
}

App::~App() {
    Logs::CreateLog("Engine stopped successfully!", Info);
    delete m_Screen;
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
    // Update time for all other classes (Ex. Events, audio, render, etc)
    // Maybe pass event to every update and then have a poll function in event that takes a component to check whether there is an event for that component
    if (m_isGameRunning) {
        m_Screen->Update();
    }
}

void App::OnShutdown() {
    m_isGameRunning = false;
}

// Stops all parts of the engine
void App::Shutdown() {
    Logs::CreateLog("Shutting down engine...", Info);
}