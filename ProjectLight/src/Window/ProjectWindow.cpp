#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_clip_space.hpp>

#include "ProjectWindow.h"
#include "../Logs/Logs.h"
#include "../OpenGL/VertexArray.h"
#include "../Shaders/Shader.h"
#include "../Events/Events.h"
#include "../Renderer/Renderer.h"
#include "../Renderer/ThirdPersonCamera/ThirdPersonCamera.h"
#include "../Input/UserInput.h"
#include "../Time/Time.h"
#include "../../Utils/Utils.cpp"
#include "../../World/World.h"
#include "../../UI/UI.h"

#include "../App.h"

#include <iostream>

ProjectWindow::ProjectWindow(): m_Window(nullptr) {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
}

ProjectWindow::~ProjectWindow() {
    Logs::CreateLog("Destroying window", Warning);
    if (m_World) {
        m_World->Destroy();
        m_World.release();
    }
    if (m_UI) {
        m_UI->Destroy();
        m_UI.release();
    }
    glfwDestroyWindow(m_Window);
    m_Window = nullptr;
    glfwTerminate();
}

void ProjectWindow::Init(int height, int width, bool fullscreen) {
    m_WindowData.Title = "GameEngine";
    m_WindowData.Width = height;
    m_WindowData.Height = width;

    m_Window = glfwCreateWindow(m_WindowData.Height,  m_WindowData.Width, m_WindowData.Title.c_str(), NULL, NULL);
    glfwMakeContextCurrent(m_Window);
    glfwSwapInterval(0); // Turns off VSync
    int count;
    GLFWmonitor** monitors = glfwGetMonitors(&count);
    const GLFWvidmode* mode = glfwGetVideoMode(monitors[0]);
    // glfwSetWindowMonitor(m_Window, monitors[0], 0, 0, mode->width, mode->height, mode->refreshRate);
    glfwSetFramebufferSizeCallback(m_Window, UpdateWindowSize);

    if (m_Window == NULL)
    {
        Logs::CreateLog("Failed to create GLFW window", Error);
        glfwTerminate();
        return;
    }
    glfwMakeContextCurrent(m_Window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        Logs::CreateLog("Failed to initialize glad", Error);
        return;
    }

    if (fullscreen) {
        glViewport(0, 0, mode->width, mode->height);
    }

    // This stores any data I want in the GLFW window
    // We then use that to store a callback which is then used to dispatch the event in the OnEvent function below
    glfwSetWindowUserPointer(m_Window, &m_WindowData);
    m_WindowData.EventCallback = BIND_EVENT_FN(ProjectWindow::OnEvent);

    glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* window) {
        std::cout << "TESTING2" << "\n";
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
        WindowCloseEvent event;
        data.EventCallback(event);
    });

    CreateWorldObjects();
}

void ProjectWindow::CreateWorldObjects() {
    glm::mat4 ProjectionMatrix = glm::perspective(glm::radians(45.0f), (float)16/9, 0.1f, 100.0f);
    ThirdPersonCamera::CreateRenderer(ProjectionMatrix);
    
    UserInput::Init(m_Window);
    m_World.reset(new World());
    m_World->CreateItems();
    m_UI.reset(new UI());
    m_UI->CreateItems();
}

void ProjectWindow::Update() {
    Time::Update();
    UserInput::IsScrollWheelMoved();
    
    DefaultRenderer::SetClearColour({ 0.0f, 0.0f, 0.0f, 1.0f });
    DefaultRenderer::Clear();

    m_World->Render();
    m_UI->Render();

    glfwSwapBuffers(m_Window);
    glfwPollEvents();

    std::string s = "Delta: " + std::to_string(Time::GetDeltaTime()) + " Elapsed: " + std::to_string(Time::GetElapsedTime()) + " FrameRate: " + std::to_string(Time::GetFrameRate());
    // Logs::CreateLog(s.c_str(), Info);

    // if (glfwWindowShouldClose(m_Window)) {
    //    EventSystem::AddEvent(ADDRESS_APPLICATION, ACTION_OPEN_SHUTDOWN);
    // }
}

void ProjectWindow::OnEvent(Event& e) {
    EventDispatcher dispatcher(e);
    dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(ProjectWindow::OnWindowClose));
}

bool ProjectWindow::OnWindowClose(WindowCloseEvent& e){
    // m_Shutdown();
    App::OnShutdown();
    return true;
}

void UpdateWindowSize(GLFWwindow* window, int width, int height) {
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

