#include <glad/glad.h>
#include "Tile.h"
#include "../../Renderer/Renderer.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"
#include <iostream>
#include <vector>

Tile::Tile() {
    SetVertexArray();
    SetShaders();
}

Tile::Tile(glm::vec4 color, glm::vec3 position) {
    SetVertexArray();
    SetShaders();
    m_Color = color;
    m_Position = position;
}

Tile::~Tile() {
    delete m_Shader;
}

void Tile::SetVertexArray() {
    // Goes counter clockwise
    float vertices[] = {
        0.0f, 0.0f, 0.0f,    // 0
        0.0f, 0.0f, 0.5f,    // 1
        -0.5f, 0.0f, 0.25f,  // 2
        -0.5f, 0.0f, -0.25f, // 3
        0.0f, 0.0f, -0.5f,   // 4
        0.5f, 0.0f, -0.25f,  // 5
        0.5f, 0.0f, 0.25f,   // 6

        0.0f, -1.0f, 0.0,     // 7
        0.0f, -1.0f, 0.5,     // 8
        -0.5f, -1.0f, 0.25,   // 9
        -0.5f, -1.0f, -0.25,  // 10
        0.0f, -1.0f, -0.5,    // 11
        0.5f, -1.0f, -0.25,   // 12
        0.5f, -1.0f, 0.25,    // 13
    };

    std::vector<unsigned int> test = {
        1, 2, 0,
        2, 3, 0,
        3, 4, 0,
        4, 5, 0,
        5, 6, 0,
        1, 6, 0,

        8, 9, 7,
        9, 10, 7,
        10, 11, 7,
        11, 12, 7,
        12, 13, 7,
        8, 13, 7,

        1, 8, 2,
        2, 8, 9,
        2, 3, 9,
        3, 9, 10,
        3, 4, 10,
        4, 10, 11,
        4, 5, 11,
        5, 11, 12,
        5, 6, 12,
        6, 12, 13,
        6, 1, 13,
        1, 13, 8,
    };

    unsigned int indices[] = {
        1, 2, 0,
        2, 3, 0,
        3, 4, 0,
        4, 5, 0,
        5, 6, 0,
        1, 6, 0,

        8, 9, 7,
        9, 10, 7,
        10, 11, 7,
        11, 12, 7,
        12, 13, 7,
        8, 13, 7,

        1, 8, 2,
        2, 8, 9,
        2, 3, 9,
        3, 9, 10,
        3, 4, 10,
        4, 10, 11,
        4, 5, 11,
        5, 11, 12,
        5, 6, 12,
        6, 12, 13,
        6, 1, 13,
        1, 13, 8,
    };

    m_NumIndices = test.size();

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_EBO);
    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 42, vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(float) * m_NumIndices, test.data(), GL_STATIC_DRAW);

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

void Tile::SetShaders() {
    m_Shader = new Shader("Hexagon/Hexagon.vert", "Hexagon/Hexagon.frag");
    m_Shader->Bind();
}

void Tile::Render() {
    m_Shader->Bind();
    glm::mat4 mvp = Renderer::GetModelViewMatrix();
    m_Shader->UploadUniformMat4("MVP", mvp);
    m_Shader->UploadUniformVec4("a_color", m_Color);
    m_Shader->UploadUniformVec3("a_transform", m_Position);
    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, m_NumIndices, GL_UNSIGNED_INT, 0);
}