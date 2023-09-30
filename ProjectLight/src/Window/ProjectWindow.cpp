#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_clip_space.hpp>

#include "ProjectWindow.h"
#include "../Logs/Logs.h"
#include "../OpenGL/VertexArray.h"
#include "../Shaders/Shader.h"
#include "../Events/Events.h"
#include "../Renderer/Renderer.h"
#include "../Input/UserInput.h"
#include "../../Utils/Utils.cpp"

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
    glfwDestroyWindow(m_Window);
    m_Window = nullptr;
    glfwTerminate();
}

void ProjectWindow::Create(int height, int width, bool fullscreen) {
    m_Window = glfwCreateWindow(height, width, "GameEngine", NULL, NULL);
    glfwMakeContextCurrent(m_Window);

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

    glm::mat4 ProjectionMatrix = glm::perspective(glm::radians(45.0f), (float)16/9, 0.1f, 100.0f);
    Renderer::CreateRenderer(ProjectionMatrix);
    UserInput::Init(m_Window);
}

void ProjectWindow::Update() {
    //m_Renderer->Update();
    //m_Scene->Render();
    UserInput::IsScrollWheelMoved();
    Renderer::SetClearColour({ 0.2f, 0.3f, 0.3f, 1.0f });
    Renderer::Clear();

    Shader shader = Shader("Cube/Cube.vert", "Cube/Cube.frag");
    VertexArray va = VertexArray();

    Renderer::RenderBuffer(&shader, &va);

    glfwSwapBuffers(m_Window);
    glfwPollEvents();

    if (glfwWindowShouldClose(m_Window)) {
        EventSystem::AddEvent(ADDRESS_APPLICATION, ACTION_OPEN_SHUTDOWN);
    }
}