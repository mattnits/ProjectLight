// #include <glad/glad.h>
// #include "Hexagon.h"
// #include "../../Renderer/Renderer.h"
// #include "../../OpenGL/VertexArray.h"
// #include "../../Shaders/Shader.h"
// #include <iostream>

// Hexagon::Hexagon() {
//     SetVertexArray();
//     SetColorArray();
//     SetShaders();
// }

// Hexagon::~Hexagon() {
//     delete m_Shader;
//     delete m_VertexArray;
// }

// void Hexagon::SetVertexArray() {
//     // Goes counter clockwise
//     float vertices[] = {
//         0.0f, 0.0f, -1.0f, // Top Left
//         -1.0f, 0.5f, -1.0f,
//         0.0f, 1.0f, -1.0f, 

//         -1.0f, 0.5f,-1.0f, // Bottom Left
//         -1.0f, -0.5f,-1.0f,
//         0.0f, 0.0f,-1.0f, 

//         -1.0f, -0.5f,-1.0f, 
//         0.0f, -1.0f,-1.0f,
//         0.0f, 0.0f,-1.0f, 

//         1.0f, -0.5f, -1.0f, 
//         0.0f, -1.0f, -1.0f,
//         0.0f, 0.0f, -1.0f,

//         1.0f, -0.5f,-1.0f, 
//         1.0f, 0.5f,-1.0f,
//         0.0f, 0.0f,-1.0f,

//         0.0f, 1.0f,-1.0f, 
//         1.0f, 0.5f,-1.0f,
//         0.0f, 0.0f,-1.0f,
//     };

//     // // Goes counter clockwise
//     // float positions[] = {
//     //     0.0f, 0.0f, -1.0f,   // 0
//     //     0.0f, 1.0f, -1.0f,   // 1
//     //     -1.0f, 0.5f, -1.0f,  // 2
//     //     -1.0f, -0.5f, -1.0f, // 3
//     //     0.0f, -1.0f, -1.0f,  // 4
//     //     1.0f, -0.5f, -1.0f,  // 5
//     //     1.0f, 0.5f, -1.0f,   // 6
//     // };

//     // unsigned int indices[] = {
//     //     1, 2, 0,
//     //     2, 3, 0,
//     //     3, 4, 0,
//     //     4, 5, 0,
//     //     5, 6, 0,
//     //     1, 6, 0,
//     // };

//     m_VertexArray = new VertexArray(vertices, 54, 0, 3, 0, 0);
// }

// void Hexagon::SetColorArray() {
//     float positions[] = {
//         0.91f, 0.0f, 0.196f, 1.0f, 
//         0.91f, 0.0f, 0.196f, 1.0f,  
//         0.91f, 0.0f, 0.196f, 1.0f,  

//         0.0f, 0.125f, 0.91f, 1.0f, 
//         0.0f, 0.125f, 0.91f, 1.0f, 
//         0.0f, 0.125f, 0.91f, 1.0f, 

//         0.91f, 0.0f, 0.196f, 1.0f, 
//         0.91f, 0.0f, 0.196f, 1.0f,  
//         0.91f, 0.0f, 0.196f, 1.0f, 

//         0.0f, 0.125f, 0.91f, 1.0f, 
//         0.0f, 0.125f, 0.91f, 1.0f, 
//         0.0f, 0.125f, 0.91f, 1.0f,

//         0.91f, 0.0f, 0.196f, 1.0f, 
//         0.91f, 0.0f, 0.196f, 1.0f,  
//         0.91f, 0.0f, 0.196f, 1.0f, 

//         0.0f, 0.125f, 0.91f, 1.0f, 
//         0.0f, 0.125f, 0.91f, 1.0f, 
//         0.0f, 0.125f, 0.91f, 1.0f,
//     };


//     m_ColorArray = new VertexArray(positions, 72, 0, 3, 0, 0);
// }

// void Hexagon::SetShaders() {
//     m_Shader = new Shader("Hexagon/Hexagon.vert", "Hexagon/Hexagon.frag");
// }


// void Hexagon::Render() {
//     Shader shader = Hexagon::GetShader();
//     VertexArray va = Hexagon::GetVertexArray();
//     VertexArray ca = Hexagon::GetColorArray();
//     glm::mat4 mvp = Renderer::GetModelViewMatrix();
//     shader.Bind();
//     shader.UploadUniformMat4("MVP", mvp);

//     glBindVertexArray(va.GetVertexBuffer());

//     if (ca.GetVertexBuffer() != NULL) {
//         glEnableVertexAttribArray(1);
//         glBindBuffer(GL_ARRAY_BUFFER, ca.GetVertexBuffer());
//         glVertexAttribPointer(
//             1,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
//             4,                  // size
//             GL_FLOAT,           // type
//             GL_FALSE,           // normalized?
//             0,                  // stride
//             (void*)0            // array buffer offset
//         );
//     }

//     glDrawArrays(GL_TRIANGLES, 0, 36); // Starting from vertex 0; 3 vertices total -> 1 triangle
//     // glDrawElements(GL_TRIANGLES, 18, GL_UNSIGNED_INT, 0);
//     // glDisableVertexAttribArray(0);
//     // glDisableVertexAttribArray(1);
// }