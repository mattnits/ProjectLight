// #include <glad/glad.h>
// #include "Triangle.h"
// #include "../../Renderer/Renderer.h"
// #include "../../OpenGL/VertexArray.h"
// #include "../../Shaders/Shader.h"

// Triangle::Triangle() {
//     SetVertexArray();
//     SetShaders();
// }

// Triangle::~Triangle() {
//     delete m_Shader;
//     delete m_VertexArray;
// }

// void Triangle::SetVertexArray() {
//     float positions[] = {
//         -0.8f, -0.6f, 0.0f,
//         0.3f, -0.4f, 0.0f,
//         0.0f, 0.2f, 0.0f
//     };
//     //m_VertexArray = new VertexArray(positions, 9);
// }

// void Triangle::SetShaders() {
//     m_Shader = new Shader("Triangle/Triangle.vert", "Triangle/Triangle.frag");
// }

// void Triangle::Render() {
//     Shader shader = Triangle::GetShader();
//     VertexArray va = Triangle::GetVertexArray();
//     shader.Bind();
//     glm::mat4 mvp = Renderer::GetModelViewMatrix();
//     // shader.UploadUniformMat4("MVP", mvp);
//     // shader.UploadUniformVec3("color", glm::vec3(0.3f, 0.5f, 0.4f));

//     glEnableVertexAttribArray(0);
//     glBindBuffer(GL_ARRAY_BUFFER, va.GetVertexBuffer());
//     glVertexAttribPointer(
//         0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
//         3,                  // size
//         GL_FLOAT,           // type
//         GL_FALSE,           // normalized?
//         3 * sizeof(float),  // stride
//         (void*)0            // array buffer offset
//     );
//     glDrawArrays(GL_TRIANGLES, 0, 3);
//     glDisableVertexAttribArray(0);    
// }