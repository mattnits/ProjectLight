#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_clip_space.hpp>

#include "src/Logs/Logs.h"

#include "ProjectWindow.h"
#include "src/OpenGL/VertexArray.h"
#include "src/Shaders/Shader.h"
#include "src/Events/Events.h"
#include "src/Renderer/Renderer.h"
#include "src/Time/Time.h"
#include "World/World.h"
#include "UI/UI.h"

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
    m_World.reset();// TODO: Make sure all cleanup is done inside the world before resetting ptr
    if (m_UI) {
        m_UI->Destroy();
        m_UI.release();
    }
    glfwDestroyWindow(m_Window);
    m_Window = nullptr;
    glfwTerminate();
}

void ProjectWindow::init(int height, int width, bool fullscreen) {
    m_WindowData.Title = "GameEngine";
    m_WindowData.Width = width;
    m_WindowData.Height = height;

    m_Window = glfwCreateWindow(m_WindowData.Height,  m_WindowData.Width, m_WindowData.Title.c_str(), NULL, NULL);
    glfwMakeContextCurrent(m_Window);
    glfwSwapInterval(0); // Turns off VSync (1 = on and 0 = off)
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
    m_WindowData.EventCallback = BIND_EVENT_FN(ProjectWindow::onEvent);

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

    glfwSetInputMode(m_Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    createWorldObjects();
}

void ProjectWindow::createWorldObjects() {
    m_World.reset(new World());
    m_UI.reset(new UI());
    m_UI->CreateItems();
}

void ProjectWindow::update() {
    Time::Update();
    
    DefaultRenderer::SetClearColour({ 0.0f, 0.0f, 0.0f, 1.0f });
    DefaultRenderer::Clear();

    // ThirdPersonCamera::CheckCameraMovement(m_Window);

    m_World->render(m_Window);
    m_UI->Render();

    glfwSwapBuffers(m_Window);
    glfwPollEvents();
}

void ProjectWindow::onEvent(Event& e) {
    EventDispatcher dispatcher(e);
    dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(ProjectWindow::onWindowClose));
    dispatcher.Dispatch<WindowResizeEvent>(BIND_EVENT_FN(ProjectWindow::onWindowResize));
    dispatcher.Dispatch<KeyPressedEvent>(BIND_EVENT_FN(ProjectWindow::onHandleKeypress));
}

bool ProjectWindow::onWindowClose(WindowCloseEvent& e) {
    App::OnShutdown();
    return true;
}

bool ProjectWindow::onWindowResize(WindowResizeEvent& e) {
    glViewport(0, 0, e.GetWidth(), e.GetHeight());
    return true;
}

bool ProjectWindow::onHandleKeypress(KeyPressedEvent& e) {
    m_World->handleInput(e);
    return true;
}

