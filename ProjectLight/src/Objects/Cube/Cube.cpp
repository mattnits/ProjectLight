 #include <glad/glad.h>
#include "Cube.h"
#include "../../Renderer/Renderer.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"
#include "../../Events/Events.h"
#include "../../../Utils/Utils.cpp"
#include <vector>
#include <iostream>

Cube::Cube(glm::vec3 position, glm::vec3 size, glm::vec4 color) {
    SetVertexArray();
    SetShaders();
    m_Color = color;
    m_Position = position;
    collider.reset(new CubeCollider());
}

Cube::~Cube() {
    delete m_Shader;
}

void Cube::SetVertexArray() {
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

void Cube::SetShaders() {
    m_Shader = new Shader("Cube/Cube.vert", "Cube/Cube.frag");
    m_Shader->Bind();
}

void Cube::CheckCollision(std::vector<WorldObject*> objects) {
    collider->CheckCollision();
    for (auto obj = objects.cbegin(); obj != objects.cend(); ++obj) {
        std::cout << (*obj)->GetPosition().x << ", "  << m_Position.x <<  "<< X >> " <<   (*obj)->GetPosition().z <<  ", " << m_Position.z << " << Z\n";
        if ( (*obj)->GetPosition().x == m_Position.x && (*obj)->GetPosition().z == m_Position.z
            && (*obj)->GetPosition().y < m_Position.y && (*obj)->GetPosition().y >= (m_Position.y + collider->GetVelocity()) ) {
            collider->SetCollision(true);
            m_Position.y == (*obj)->GetPosition().y;
            break;
        } else if (collider->HasCollision()) {
            collider->SetCollision(false);  
        }
    }
    
    m_Position.y += collider->GetVelocity();
}

void Cube::CheckInput() {
    if (!EventSystem::CurrentValue.Action || EventSystem::CurrentValue.Address != ADDRESS_PLAYER) return;

    if (EventSystem::CurrentValue.Action == ACTION_MOVE_UP) { m_Position.z -= 1; }
    if (EventSystem::CurrentValue.Action == ACTION_MOVE_DOWN) { m_Position.z += 1; }
    if (EventSystem::CurrentValue.Action == ACTION_MOVE_LEFT) { m_Position.x -= 1; }
    if (EventSystem::CurrentValue.Action == ACTION_MOVE_RIGHT) { m_Position.x += 1; }
}

void Cube::Render() {
    glm::mat4 mvp = Renderer::GetModelViewMatrix();
    m_Shader->UploadUniformMat4("MVP", mvp);
    m_Shader->UploadUniformVec4("a_color", m_Color);
    m_Shader->UploadUniformVec3("a_transform", m_Position);
    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, m_NumIndices, GL_UNSIGNED_INT, 0);
}