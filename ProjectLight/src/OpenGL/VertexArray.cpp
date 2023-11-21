#include "VertexArray.h"
#include <glad/glad.h>
#include <vector>
#include <stdio.h>
#include <iostream>

VertexArray::VertexArray(glm::vec4 positions[]) {
    glGenVertexArrays(1, &m_VertexArray);
    glBindVertexArray(m_VertexArray);

    glGenBuffers(1, &m_vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    glBufferData(GL_ARRAY_BUFFER, sizeof(positions), positions, GL_STATIC_DRAW);
}

VertexArray::VertexArray(float positions[], int size, int index) {
    glGenVertexArrays(1, &m_VertexArray);
    glBindVertexArray(m_VertexArray);

    glGenBuffers(1, &m_vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * size, positions, GL_STATIC_DRAW);
}