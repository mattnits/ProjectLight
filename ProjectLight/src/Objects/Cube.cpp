#include <glad/glad.h>
#include "Cube.h"
#include "../Renderer/Renderer.h"
#include "../OpenGL/VertexArray.h"
#include "../Shaders/Shader.h"

Cube::Cube() {
    SetVertexArray();
    SetShaders();
}

Cube::~Cube() {
    delete m_Shader;
    delete m_VertexArray;
}

void Cube::SetVertexArray() {
    m_VertexArray = new VertexArray();
}

void Cube::SetShaders() {
    m_Shader = new Shader("Cube/Cube.vert", "Cube/Cube.frag");
}


void Cube::Render() {
    Shader shader = Cube::GetShader();
    VertexArray va = Cube::GetVertexArray();
    shader.Bind();
    glm::mat4 mvp = Renderer::GetModelViewMatrix();
    shader.UploadUniformMat4("MVP", mvp);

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
}