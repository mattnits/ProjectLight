#include <glad/glad.h>
#include "Player.h"
#include "../../World/WorldObject.h"
#include "../../../Physics/CubeCollider/CubeCollider.h"
#include "../../../src/Renderer/Renderer.h"
#include "../../../src/Renderer/ThirdPersonCamera/ThirdPersonCamera.h"
#include "../../../src/OpenGL/VertexArray.h"
#include "../../../src/Shaders/Shader.h"
#include "../../../src/Events/Events.h"
#include "src/Time/Time.h";
#include <vector>
#include <iostream>
#include <GLFW/glfw3.h>

Player::Player() {
    m_Health = 10.0f;
    m_MaxHealth = 10.0f;
    m_MovementSpeed = 5.f;
    m_Color = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);
    m_Collider.reset(new CubeCollider());
    SetVertexArray();
    SetShaders();
    ThirdPersonCamera::SetCameraPosition(0.0f, m_Position.y + 5.0f, m_Position.z + 4.0f);
}

Player::~Player() {
    delete m_Shader;
    m_Collider.release();
}

void Player::SetVertexArray() {
    float vertices[] = {
        -0.25f, 1.0f, 0.25f,   // 0
        -0.25f, 1.0f, -0.25f,  // 1
        0.25f, 1.0f, -0.25f,   // 2
        0.25f, 1.0f, 0.25f,    // 3

        -0.25f, 0.0f, 0.25f,   // 4
        -0.25f, 0.0f, -0.25f,  // 5
        0.25f, 0.0f, -0.25f,   // 6
        0.25f, 0.0f, 0.25f,    // 7
    };

    std::vector<unsigned int> indices = {
        0, 2, 3, // Top Face
        0, 1, 2,
        4, 6, 7, // Bottom Face
        4, 5, 6,
        0, 4, 1, // Sides
        4, 5, 1,
        1, 5, 2, 
        5, 6, 2,
        2, 6, 3,
        6, 3, 7,
        0, 4, 3,
        4, 3, 7,
    };

    m_NumIndices = indices.size();

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_EBO);
    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 24, vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(float) * m_NumIndices, indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        0,  // stride
        (void*)0            // array buffer offset
    );
    
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
}

void Player::SetShaders() {
    m_Shader = new Shader("Cube/Cube.vert", "Cube/Cube.frag");
    m_Shader->Bind();
}

void Player::CheckCollision(std::vector<WorldObject*> objects) {
    m_Collider->CheckCollision();
    for (auto obj = objects.cbegin(); obj != objects.cend(); ++obj) {
        if ( (*obj)->GetPosition().x == m_Position.x && (*obj)->GetPosition().z == m_Position.z
            && (*obj)->GetPosition().y < m_Position.y && (*obj)->GetPosition().y >= (m_Position.y + m_Collider->GetVelocity()) ) {
            m_Collider->SetCollision(true);
            m_Position.y == (*obj)->GetPosition().y;
            break;
        } else if (m_Collider->HasCollision()) {
            m_Collider->SetCollision(false);  
        }
    }
    
    m_Position.y += m_Collider->GetVelocity();
}

void Player::CheckInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        m_Position.z -= m_MovementSpeed * Time::GetDeltaTime();
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        m_Position.x -= m_MovementSpeed * Time::GetDeltaTime();
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        m_Position.z += m_MovementSpeed * Time::GetDeltaTime();
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        m_Position.x += m_MovementSpeed * Time::GetDeltaTime();
    PrintPosition();
}

void Player::Render(GLFWwindow* window) {
    CheckInput(window);
    m_Shader->Bind();
    glm::mat4 mvp = ThirdPersonCamera::GetModelViewMatrix();
    m_Shader->UploadUniformMat4("MVP", mvp);
    m_Shader->UploadUniformVec4("a_color", m_Color);
    m_Shader->UploadUniformVec3("a_transform", m_Position);
    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, m_NumIndices, GL_UNSIGNED_INT, 0);
}