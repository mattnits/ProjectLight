#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_clip_space.hpp>

#include "src/Logs/Logs.h"

#include "ProjectWindow.h"
#include "../OpenGL/VertexArray.h"
#include "../Shaders/Shader.h"
#include "../Events/Events.h"
#include "../Renderer/Renderer.h"
#include "../Renderer/ThirdPersonCamera/ThirdPersonCamera.h"
#include "../Input/UserInput.h"
#include "../Time/Time.h"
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
    World::Destroy();
    if (m_UI) {
        m_UI->Destroy();
        m_UI.release();
    }
    glfwDestroyWindow(m_Window);
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    m_Window = nullptr;
    glfwTerminate();
}

void ProjectWindow::Init(int height, int width, bool fullscreen) {
    m_WindowData.Title = "GameEngine";
    m_WindowData.Width = width;
    m_WindowData.Height = height;

    m_Window = glfwCreateWindow(m_WindowData.Height,  m_WindowData.Width, m_WindowData.Title.c_str(), NULL, NULL);
    glfwMakeContextCurrent(m_Window);
    glfwSwapInterval(0); // Turns off VSync
    int count;
    GLFWmonitor** monitors = glfwGetMonitors(&count);
    const GLFWvidmode* mode = glfwGetVideoMode(monitors[0]);
    // glfwSetWindowMonitor(m_Window, monitors[0], 0, 0, mode->width, mode->height, mode->refreshRate);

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
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
        WindowCloseEvent event;
        data.EventCallback(event);
    });

    glfwSetFramebufferSizeCallback(m_Window, [](GLFWwindow* window, int width, int height) {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
        WindowResizeEvent event(width, height);
        data.EventCallback(event);
    });

    glfwSetKeyCallback(m_Window, [](GLFWwindow* window, int key, int scancode, int action, int mods) {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
        switch (action) {
            case GLFW_PRESS:
            {
                KeyPressedEvent event(key, 0);
                data.EventCallback(event);
                break;
            }
            case GLFW_RELEASE:
            {
                KeyReleasedEvent event(key);
                data.EventCallback(event);
                break;
            }
            case GLFW_REPEAT:
            {
                KeyPressedEvent event(key, true);
                data.EventCallback(event);
                break;
            }
        }
    });

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(m_Window, true);
    ImGui_ImplOpenGL3_Init("#version 400");

    CreateWorldObjects();
}

void ProjectWindow::CreateWorldObjects() {
    glm::mat4 ProjectionMatrix = glm::perspective(glm::radians(45.0f), (float)16/9, 0.1f, 100.0f);
    ThirdPersonCamera::CreateRenderer(ProjectionMatrix);
    
    UserInput::Init(m_Window);
    World::Init();
    m_UI.reset(new UI());
    m_UI->CreateItems();
}

void ProjectWindow::Update() {
    Time::Update();
    UserInput::IsScrollWheelMoved();
    
    DefaultRenderer::SetClearColour({ 0.0f, 0.0f, 0.0f, 1.0f });
    DefaultRenderer::Clear();

    World::Render();
    m_UI->Render();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Test Window");
    ImGui::Text("Hello World");
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(m_Window);
    glfwPollEvents();

    std::string s = "Delta: " + std::to_string(Time::GetDeltaTime()) + " Elapsed: " + std::to_string(Time::GetElapsedTime()) + " FrameRate: " + std::to_string(Time::GetFrameRate());
}

void ProjectWindow::OnEvent(Event& e) {
    EventDispatcher dispatcher(e);
    dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(ProjectWindow::OnWindowClose));
    dispatcher.Dispatch<WindowResizeEvent>(BIND_EVENT_FN(ProjectWindow::OnWindowResize));
    dispatcher.Dispatch<KeyPressedEvent>(BIND_EVENT_FN(ProjectWindow::OnHandleKeypress));
}

bool ProjectWindow::OnWindowClose(WindowCloseEvent& e) {
    App::OnShutdown();
    return true;
}

bool ProjectWindow::OnWindowResize(WindowResizeEvent& e) {
    glViewport(0, 0, e.GetWidth(), e.GetHeight());
    return true;
}

bool ProjectWindow::OnHandleKeypress(KeyPressedEvent& e) {
    World::HandleInput(e);
    return true;
}

