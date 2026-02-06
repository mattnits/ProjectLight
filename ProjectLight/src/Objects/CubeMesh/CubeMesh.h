#pragma once
#include <glad/glad.h>

class CubeMesh {
public:
    static void Init();
    static void Destroy();
    static void Bind();
    static void Unbind();
    static void Draw();

private:
    static GLuint m_VAO, m_VBO, m_EBO;
    static int m_NumIndices;
};