#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>

#include "ProjectWindow.h"
#include "../Logs/Logs.h"
#include "../OpenGL/VertexArray.h"
#include "../Shaders/Shader.h"
#include "../Events/Events.h"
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

}

void ProjectWindow::Update() {
    //m_Renderer->SetClearColour({ 0.2f, 0.3f, 0.3f, 1.0f });
    //m_Renderer->Clear();
    //m_Renderer->Update();

    //m_Scene->Render();
    int width, height;

    glfwGetWindowSize(m_Window, &width, &height);
    glm::mat4 Projection(1.0f);
    glm::mat4 View(1.0f);
    glm::mat4 Model(1.0f);
    glm::mat4 mvp(1.0f);
    Projection = glm::perspective(glm::radians(45.0f), (float)16/9, 0.1f, 100.0f);
    View = glm::lookAt(
        glm::vec3(4,3,3), // Camera is at (4,3,3), in World Space
        glm::vec3(0,0,0), // and looks at the origin
        glm::vec3(0,1,0)  // Head is up (set to 0,-1,0 to look upside-down)
    );
    // Model matrix : an identity matrix (model will be at the origin)
    Model = glm::mat4(1.0f);
    mvp = Projection * View * Model; // Remember, matrix multiplication is the other way around
    Shader shader = Shader("Cube/Cube.vert", "Cube/Cube.frag");
    shader.Bind();
    shader.UploadUniformMat4("MVP", mvp);
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    VertexArray va = VertexArray();
    // 1st attribute buffer : vertices
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, va.getArray());
    glVertexAttribPointer(
        0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        0,                  // stride
        (void*)0            // array buffer offset
    );
    // Draw the triangle !
    glDrawArrays(GL_TRIANGLES, 0, 36); // Starting from vertex 0; 3 vertices total -> 1 triangle
    glDisableVertexAttribArray(0);

    glfwSwapBuffers(m_Window);
    glfwPollEvents();

    if (glfwWindowShouldClose(m_Window)) {
        EventSystem::AddEvent(ADDRESS_APPLICATION, ACTION_OPEN_SHUTDOWN);
    }
}