//  #include <glad/glad.h>
// #include "Cube.h"
// #include "../Renderer/Renderer.h"
// #include "../OpenGL/VertexArray.h"
// #include "../Shaders/Shader.h"

// Cube::Cube() {
//     SetVertexArray();
//     SetShaders();
// }

// Cube::~Cube() {
//     delete m_Shader;
//     delete m_VertexArray;
// }

// void Cube::SetVertexArray() {
//     float positions[] = {
//         -1.0f,-1.0f,-1.0f, // triangle 1 : begin
//         -1.0f,-1.0f, 1.0f,
//         -1.0f, 1.0f, 1.0f, // triangle 1 : end
//         1.0f, 1.0f,-1.0f, // triangle 2 : begin
//         -1.0f,-1.0f,-1.0f,
//         -1.0f, 1.0f,-1.0f, // triangle 2 : end
//         1.0f,-1.0f, 1.0f,
//         -1.0f,-1.0f,-1.0f,
//         1.0f,-1.0f,-1.0f,
//         1.0f, 1.0f,-1.0f,
//         1.0f,-1.0f,-1.0f,
//         -1.0f,-1.0f,-1.0f,
//         -1.0f,-1.0f,-1.0f,
//         -1.0f, 1.0f, 1.0f,
//         -1.0f, 1.0f,-1.0f,
//         1.0f,-1.0f, 1.0f,
//         -1.0f,-1.0f, 1.0f,
//         -1.0f,-1.0f,-1.0f,
//         -1.0f, 1.0f, 1.0f,
//         -1.0f,-1.0f, 1.0f,
//         1.0f,-1.0f, 1.0f,
//         1.0f, 1.0f, 1.0f,
//         1.0f,-1.0f,-1.0f,
//         1.0f, 1.0f,-1.0f,
//         1.0f,-1.0f,-1.0f,
//         1.0f, 1.0f, 1.0f,
//         1.0f,-1.0f, 1.0f,
//         1.0f, 1.0f, 1.0f,
//         1.0f, 1.0f,-1.0f,
//         -1.0f, 1.0f,-1.0f,
//         1.0f, 1.0f, 1.0f,
//         -1.0f, 1.0f,-1.0f,
//         -1.0f, 1.0f, 1.0f,
//         1.0f, 1.0f, 1.0f,
//         -1.0f, 1.0f, 1.0f,
//         1.0f,-1.0f, 1.0f
//     };

//     m_VertexArray = new VertexArray(positions, 108, 0, 3, 0, 0);
// }

// void Cube::SetShaders() {
//     m_Shader = new Shader("Cube/Cube.vert", "Cube/Cube.frag");
// }


// void Cube::Render() {
//     Shader shader = Cube::GetShader();
//     VertexArray va = Cube::GetVertexArray();
//     shader.Bind();
//     glm::mat4 mvp = Renderer::GetModelViewMatrix();
//     shader.UploadUniformMat4("MVP", mvp);
//     glDrawArrays(GL_TRIANGLES, 0, 36); // Starting from vertex 0; 3 vertices total -> 1 triangle
//     glDisableVertexAttribArray(0);
// }