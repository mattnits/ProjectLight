#include <glad/glad.h>
#include "Line.h"
#include "../../Renderer/Renderer.h"
#include "../../Renderer/ThirdPersonCamera/ThirdPersonCamera.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"
#include <iostream>

Line::Line(glm::vec3 start, glm::vec3 end, glm::vec4 color) {
    m_Start = start;
    m_End = end;
    m_Color = color;
    SetVertexArray();
    SetShaders();
}

Line::Line(const Line& line) {
    m_Start = line.m_Start;
    m_End = line.m_End;
    m_Color = line.m_Color;
    m_Shader = line.m_Shader;
    SetVertexArray();
}

Line::~Line() {
    delete m_Shader;
    // delete m_VertexArray;
}

void Line::SetVertexArray() {
    float positions[] = {
        m_Start.x, m_Start.y, m_Start.z,
        m_End.x, m_End.y, m_End.z,
    };
    m_VertexArray.reset(new VertexArray(positions, 6, false));
}

void Line::SetShaders() {
    m_Shader = new Shader("Line/Line.vert", "Line/Line.frag");
    m_Shader->Bind();
    std::cout << m_Color.x << ", " << m_Color.y << ", " << m_Color.z << "\n";
    m_Shader->UploadUniformVec3("color", m_Color);
}

void Line::Render() {
    glBindVertexArray(m_VertexArray->GetArrayBuffer());
    glm::mat4 mvp = ThirdPersonCamera::GetModelViewMatrix();
    m_Shader->UploadUniformMat4("MVP", mvp);
    glDrawArrays(GL_LINES, 0, 2);
}