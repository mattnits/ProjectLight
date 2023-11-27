#include <glad/glad.h>
#include "Line.h"
#include "../../Renderer/Renderer.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"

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
}

void Line::Render() {
    Shader shader = Line::GetShader();
    shader.Bind();
    glm::mat4 mvp = Renderer::GetModelViewMatrix();
    shader.UploadUniformMat4("MVP", mvp);
    shader.UploadUniformVec3("color", m_Color);
    glBindVertexArray(m_VertexArray->GetArrayBuffer());
    glDrawArrays(GL_LINES, 0, 2);
      
}