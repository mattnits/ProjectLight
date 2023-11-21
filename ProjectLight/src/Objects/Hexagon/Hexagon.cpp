#include <glad/glad.h>
#include "Hexagon.h"
#include "../../Renderer/Renderer.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"
#include <iostream>

Hexagon::Hexagon() {
    SetVertexArray();
    SetColorArray();
    SetShaders();
}

Hexagon::~Hexagon() {
    delete m_Shader;
    delete m_VertexArray;
}

void Hexagon::SetVertexArray() {
    // Goes counter clockwise
    float positions[] = {
        0.0f, 0.0f, -1.0f, // Top Left
        -1.0f, 0.5f, -1.0f,
        0.0f, 1.0f, -1.0f, 

        -1.0f, 0.5f,-1.0f, // Bottom Left
        -1.0f, -0.5f,-1.0f,
        0.0f, 0.0f,-1.0f, 

        -1.0f, -0.5f,-1.0f, 
        0.0f, -1.0f,-1.0f,
        0.0f, 0.0f,-1.0f, 

        1.0f, -0.5f, -1.0f, 
        0.0f, -1.0f, -1.0f,
        0.0f, 0.0f, -1.0f,

        1.0f, -0.5f,-1.0f, 
        1.0f, 0.5f,-1.0f,
        0.0f, 0.0f,-1.0f,

        0.0f, 1.0f,-1.0f, 
        1.0f, 0.5f,-1.0f,
        0.0f, 0.0f,-1.0f,

        // 0.0f, 0.0f, 1.0f, // Top Left
        // -1.0f, 0.5f, 1.0f,
        // 0.0f, 1.0f, 1.0f, 

        // -1.0f, 0.5f, 1.0f, // Bottom Left
        // -1.0f, -0.5f, 1.0f,
        // 0.0f, 0.0f, 1.0f, 

        // -1.0f, -0.5f, 1.0f, 
        // 0.0f, -1.0f, 1.0f,
        // 0.0f, 0.0f, 1.0f, 

        // 1.0f, -0.5f, 1.0f, 
        // 0.0f, -1.0f, 1.0f,
        // 0.0f, 0.0f, 1.0f,

        // 1.0f, -0.5f, 1.0f, 
        // 1.0f, 0.5f, 1.0f,
        // 0.0f, 0.0f, 1.0f,

        // 0.0f, 1.0f, 1.0f, 
        // 1.0f, 0.5f, 1.0f,
        // 0.0f, 0.0f, 1.0f,

        // -1.0f,-1.0f,-1.0f, // triangle 1 : begin
        // -1.0f,-1.0f, 1.0f,
        // -1.0f, 1.0f, 1.0f, // triangle 1 : end
        // 1.0f,-1.0f, 1.0f,
        // -1.0f,-1.0f,-1.0f,
        // 1.0f,-1.0f,-1.0f,
        // 1.0f, 1.0f,-1.0f,
        // 1.0f,-1.0f,-1.0f,
        // -1.0f,-1.0f,-1.0f,
        // -1.0f,-1.0f,-1.0f,
        // -1.0f, 1.0f, 1.0f,
        // -1.0f, 1.0f,-1.0f,
        // 1.0f,-1.0f, 1.0f,
        // -1.0f,-1.0f, 1.0f,
        // -1.0f,-1.0f,-1.0f,
        // -1.0f, 1.0f, 1.0f,
        // -1.0f,-1.0f, 1.0f,
        // 1.0f,-1.0f, 1.0f,
        // 1.0f, 1.0f, 1.0f,
        // 1.0f,-1.0f,-1.0f,
        // 1.0f, 1.0f,-1.0f,
        // 1.0f,-1.0f,-1.0f,
        // 1.0f, 1.0f, 1.0f,
        // 1.0f,-1.0f, 1.0f,
        // 1.0f, 1.0f, 1.0f,
        // 1.0f, 1.0f,-1.0f,
        // -1.0f, 1.0f,-1.0f,
        // 1.0f, 1.0f, 1.0f,
        // -1.0f, 1.0f,-1.0f,
        // -1.0f, 1.0f, 1.0f,
        // 1.0f, 1.0f, 1.0f,
        // -1.0f, 1.0f, 1.0f,
        // 1.0f,-1.0f, 1.0f
    };


    m_VertexArray = new VertexArray(positions, 54);
}

void Hexagon::SetColorArray() {
    float positions[] = {
        0.91f, 0.0f, 0.196f, 1.0f, 
        0.91f, 0.0f, 0.196f, 1.0f,  
        0.91f, 0.0f, 0.196f, 1.0f,  

        0.0f, 0.125f, 0.91f, 1.0f, 
        0.0f, 0.125f, 0.91f, 1.0f, 
        0.0f, 0.125f, 0.91f, 1.0f, 

        0.91f, 0.0f, 0.196f, 1.0f, 
        0.91f, 0.0f, 0.196f, 1.0f,  
        0.91f, 0.0f, 0.196f, 1.0f, 

        0.0f, 0.125f, 0.91f, 1.0f, 
        0.0f, 0.125f, 0.91f, 1.0f, 
        0.0f, 0.125f, 0.91f, 1.0f,

        0.91f, 0.0f, 0.196f, 1.0f, 
        0.91f, 0.0f, 0.196f, 1.0f,  
        0.91f, 0.0f, 0.196f, 1.0f, 

        0.0f, 0.125f, 0.91f, 1.0f, 
        0.0f, 0.125f, 0.91f, 1.0f, 
        0.0f, 0.125f, 0.91f, 1.0f,
    };


    m_ColorArray = new VertexArray(positions, 72);
}

void Hexagon::SetShaders() {
    m_Shader = new Shader("Hexagon/Hexagon.vert", "Hexagon/Hexagon.frag");
}


void Hexagon::Render() {
    Shader shader = Hexagon::GetShader();
    VertexArray va = Hexagon::GetVertexArray();
    VertexArray ca = Hexagon::GetColorArray();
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

    if (ca.getArray() != NULL) {
        glEnableVertexAttribArray(1);
        glBindBuffer(GL_ARRAY_BUFFER, ca.getArray());
        glVertexAttribPointer(
            1,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
            4,                  // size
            GL_FLOAT,           // type
            GL_FALSE,           // normalized?
            0,                  // stride
            (void*)0            // array buffer offset
        );
    }

    glDrawArrays(GL_TRIANGLES, 0, 18); // Starting from vertex 0; 3 vertices total -> 1 triangle
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
}