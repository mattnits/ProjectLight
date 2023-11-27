#include "VertexArray.h"
#include <glad/glad.h>
#include <vector>
#include <stdio.h>
#include <iostream>

VertexArray::VertexArray(float vertices[], int size, bool hasElementBuffer) {
    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * size, vertices, GL_STATIC_DRAW);

    if (!hasElementBuffer) {
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(
            0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
            3,                  // size
            GL_FLOAT,           // type
            GL_FALSE,           // normalized?
            3 * sizeof(float),                  // stride
            (void*)0            // array buffer offset
        );
        // glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }
}

// VertexArray::VertexArray(const VertexArray&& other) {
//     m_VAO = other.m_VAO; 
//     m_VBO = other.m_VBO;
//     m_ElementBuffer = other.m_ElementBuffer;
// }

// VertexArray::VertexArray(VertexArray&& other) {
//     m_VAO = other.m_VAO; 
//     m_VBO = other.m_VBO;
//     m_ElementBuffer = other.m_ElementBuffer;

//     other.m_VAO = -1; 
//     other.m_VBO = -1;
//     other.m_ElementBuffer = -1; 
// }

// VertexArray& VertexArray::operator=(VertexArray&& other) noexcept { 
//     // Make sure we're not assigning to ourselves 
//     if (this != &other) {  
//         // Take resources from 'other' and make them our 
//         // own 
//         m_VAO = other.m_VAO; 
//         m_VBO = other.m_VBO;
//         m_ElementBuffer = other.m_ElementBuffer;

//         // Reset 'other' to a valid but unspecified 
//         // state 
//         other.m_VAO = -1; 
//         other.m_VBO = -1;
//         other.m_ElementBuffer = -1; 
//     } 
//     return *this; 
// } 

void VertexArray::SetColorBuffer(float colors[], int size) {
    glGenBuffers(1, &m_ColorBuffer);

    glBindBuffer(GL_ARRAY_BUFFER, m_ColorBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * size, colors, GL_STATIC_DRAW);
    glVertexAttribPointer(
        1,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
        4,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        0,                  // stride
        (void*)0            // array buffer offset
    );
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0); 
}

void VertexArray::SetElementBuffer(unsigned int indicies[], int size) {
    glGenBuffers(1, &m_ElementBuffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ElementBuffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(float) * size, indicies, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        0,  // stride
        (void*)0            // array buffer offset
    );
    

    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
}

