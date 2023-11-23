#include <glad/glad.h>
#include "Line.h"
#include "../../Renderer/Renderer.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"

Line::Line(glm::vec3 start, glm::vec3 end,  bool test, glm::vec4 color) {
    SetVertexArray(start, end);
    SetShaders();
    m_Color = color;
}

Line::~Line() {
    delete m_Shader;
    delete m_VertexArray;
}

void Line::SetVertexArray(glm::vec3 start, glm::vec3 end) {
    float positions[] = {
        start.x, start.y, start.z,
        end.x, end.y, end.z,
    };
    m_VertexArray = new VertexArray(positions, 6, false);
}

void Line::SetShaders() {
    m_Shader = new Shader("Line/Line.vert", "Line/Line.frag");
}

void Line::Render() {
    Shader shader = Line::GetShader();
    VertexArray va = Line::GetVertexArray();
    shader.Bind();
    glm::mat4 mvp = Renderer::GetModelViewMatrix();
    shader.UploadUniformMat4("MVP", mvp);
    shader.UploadUniformVec3("color", m_Color);
    glBindBuffer(GL_ARRAY_BUFFER, va.GetVertexBuffer());
    glDrawArrays(GL_LINES, 0, 2);
      
}