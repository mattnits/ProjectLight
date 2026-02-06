#include "CubeMesh.h"
#include <vector>

GLuint CubeMesh::m_VAO = 0;
GLuint CubeMesh::m_VBO = 0;
GLuint CubeMesh::m_EBO = 0;
int CubeMesh::m_NumIndices = 0;

struct CubeVertex {
    float position[3];
    int faceIndex;
    float corner[2];
};

void CubeMesh::Init() {
    // Cube face definitions
    const float positions[6][4][3] = {
        // Front
        { {0,0,1}, {1,0,1}, {1,1,1}, {0,1,1} },
        // Back
        { {1,0,0}, {0,0,0}, {0,1,0}, {1,1,0} },
        // Left
        { {0,0,0}, {0,0,1}, {0,1,1}, {0,1,0} },
        // Right
        { {1,0,1}, {1,0,0}, {1,1,0}, {1,1,1} },
        // Top
        { {0,1,1}, {1,1,1}, {1,1,0}, {0,1,0} },
        // Bottom
        { {0,0,0}, {1,0,0}, {1,0,1}, {0,0,1} }
    };
    const float corners[4][2] = {
        {0,0}, {1,0}, {1,1}, {0,1}
    };

    CubeVertex vertices[24];
    unsigned int indices[36];
    int v = 0, i = 0;
    for (int face = 0; face < 6; ++face) {
        for (int cornerIdx = 0; cornerIdx < 4; ++cornerIdx) {
            for (int j = 0; j < 3; ++j)
                vertices[v].position[j] = positions[face][cornerIdx][j];
            vertices[v].faceIndex = face;
            vertices[v].corner[0] = corners[cornerIdx][0];
            vertices[v].corner[1] = corners[cornerIdx][1];
            ++v;
        }
        // Indices for two triangles per face
        int base = face * 4;
        indices[i++] = base + 0;
        indices[i++] = base + 1;
        indices[i++] = base + 2;
        indices[i++] = base + 2;
        indices[i++] = base + 3;
        indices[i++] = base + 0;
    }
    m_NumIndices = 36;

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_EBO);
    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position (location=0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(CubeVertex), (void*)offsetof(CubeVertex, position));
    glEnableVertexAttribArray(0);
    // faceIndex (location=1)
    glVertexAttribIPointer(1, 1, GL_INT, sizeof(CubeVertex), (void*)offsetof(CubeVertex, faceIndex));
    glEnableVertexAttribArray(1);
    // corner (location=2)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(CubeVertex), (void*)offsetof(CubeVertex, corner));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void CubeMesh::Destroy() {
    glDeleteVertexArrays(1, &m_VAO);
    glDeleteBuffers(1, &m_VBO);
    glDeleteBuffers(1, &m_EBO);
}

void CubeMesh::Bind() {
    glBindVertexArray(m_VAO);
}

void CubeMesh::Unbind() {
    glBindVertexArray(0);
}

void CubeMesh::Draw() {
    glDrawElements(GL_TRIANGLES, m_NumIndices, GL_UNSIGNED_INT, 0);
}