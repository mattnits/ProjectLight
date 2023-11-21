#include <glad/glad.h>
#include "Line.h"
#include "../../Renderer/Renderer.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"

Line::Line() {
    SetVertexArray();
    SetShaders();
}

Line::~Line() {
    delete m_Shader;
    delete m_VertexArray;
}

void Line::SetVertexArray() {
    float positions[] = {
        0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 1.0f,
    };
    m_VertexArray = new VertexArray(positions, 6);
}

void Line::SetShaders() {
    m_Shader = new Shader("Line/Line.vert", "Line/Line.frag");
}

void Line::Render() {
    Shader shader = Line::GetShader();
    VertexArray va = Line::GetVertexArray();
    shader.Bind();
    glm::mat4 mvp = Renderer::GetModelViewMatrix();
    // shader.UploadUniformMat4("MVP", mvp);
    shader.UploadUniformVec3("color", glm::vec3(0.3f, 0.5f, 0.4f));

    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, va.GetArray());
    glVertexAttribPointer(
        0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        3 * sizeof(float),  // stride
        (void*)0            // array buffer offset
    );
    glDrawArrays(GL_LINES, 0, 2);
    glDisableVertexAttribArray(0);    
}