#include <glad/glad.h>
#include "Tile.h"
#include "../../Renderer/Renderer.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"
#include <iostream>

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
    delete m_VertexArray;
}

void Tile::SetVertexArray() {
    // Goes counter clockwise
    float vertices[] = {
        0.0f, 1.0f, 0.0f,   // 0
        0.0f, 1.0f, 1.0f,   // 1
        -1.0f, 1.0f, 0.5f,  // 2
        -1.0f, 1.0f, -0.5f, // 3
        0.0f, 1.0f, -1.0f,  // 4
        1.0f, 1.0f, -0.5f,  // 5
        1.0f, 1.0f, 0.5f,   // 6

        0.0f, 0.0f, 0.0,   // 7
        0.0f, 0.0f, 1.0,   // 8
        -1.0f, 0.0f, 0.5,  // 9
        -1.0f, 0.0f, -0.5, // 10
        0.0f, 0.0f, -1.0,  // 11
        1.0f, 0.0f, -0.5,  // 12
        1.0f, 0.0f, 0.5,   // 13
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

        // 1, 8, 2,
        // 2, 8, 9,
        // 2, 10, 3,
        // 3, 10, 11,
    };

    m_NumIndices = 36;

    m_VertexArray = new VertexArray(vertices, 42, true);
    m_VertexArray->SetElementBuffer(indices, m_NumIndices);

}

void Tile::SetShaders() {
    m_Shader = new Shader("Hexagon/Hexagon.vert", "Hexagon/Hexagon.frag");
}

void Tile::Render() {
    Shader shader = Tile::GetShader();
    VertexArray va = Tile::GetVertexArray();
    glm::mat4 mvp = Renderer::GetModelViewMatrix();
    shader.Bind();
    shader.UploadUniformMat4("MVP", mvp);
    shader.UploadUniformVec4("a_color", m_Color);
    shader.UploadUniformVec3("a_transform", m_Position);

    glBindVertexArray(va.GetArrayBuffer());
    glDrawElements(GL_TRIANGLES, m_NumIndices, GL_UNSIGNED_INT, 0);
}