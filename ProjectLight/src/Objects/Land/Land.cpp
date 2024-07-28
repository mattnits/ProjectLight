#include <glad/glad.h>
#include "Land.h"
#include "../../Renderer/Renderer.h"
#include "../../Renderer/ThirdPersonCamera/ThirdPersonCamera.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"
#include "../../OpenGL/Texture.h"
#include <iostream>
#include <vector>

Land::Land() {
    SetVertexArray();
    SetShaders();
}

Land::Land(glm::vec3 position) {
    SetVertexArray();
    SetShaders();
    m_Position = position;
}

Land::~Land() {
    delete m_Shader;
    delete m_Texture;
}

void Land::SetVertexArray() {
    m_Texture = new Texture("grass.jpg");

    std::vector<float> vertices;
    // std::vector<float> normals;
    std::vector<int> indices;
    for (int i=0; i < m_VERTEX_COUNT; i++){
        for (int j=0; j < m_VERTEX_COUNT; j++){
            vertices.push_back( (float)j/((float)m_VERTEX_COUNT - 1) * m_SIZE );
            vertices.push_back(0);
            vertices.push_back( (float)i/((float)m_VERTEX_COUNT - 1) * m_SIZE );
            // normals.push_back(0);
            // normals.push_back(1);
            // normals.push_back(0);
            vertices.push_back( (float)j/((float)m_VERTEX_COUNT - 1) * m_SIZE );
            vertices.push_back( (float)i/((float)m_VERTEX_COUNT - 1) * m_SIZE );
        }
    }
    for (int gz = 0; gz < m_VERTEX_COUNT-1; gz++) {
        for (int gx = 0; gx < m_VERTEX_COUNT-1; gx++) {
            int topLeft = (gz*m_VERTEX_COUNT)+gx;
            int topRight = topLeft + 1;
            int bottomLeft = ((gz+1)*m_VERTEX_COUNT)+gx;
            int bottomRight = bottomLeft + 1;
            indices.push_back(topLeft);
            indices.push_back(bottomLeft);
            indices.push_back(topRight);
            indices.push_back(topRight);
            indices.push_back(bottomLeft);
            indices.push_back(bottomRight);
        }
    }

    m_NumIndices = indices.size();

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_EBO);
    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(float) * m_NumIndices, indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        5 * sizeof(float),  // stride
        (void*)0            // array buffer offset
    );

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1, 
        2, 
        GL_FLOAT, 
        GL_FALSE, 
        5 * sizeof(float), 
        (void*)(3 * sizeof(float))
    );
    
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
}

void Land::SetShaders() {
    m_Shader = new Shader("Land/Land.vert", "Land/Land.frag");
    m_Shader->Bind();
}

void Land::Render() {
    m_Shader->Bind();
    glm::mat4 mvp = ThirdPersonCamera::GetModelViewMatrix();
    m_Shader->UploadUniformMat4("MVP", mvp);
    m_Shader->UploadUniformVec3("a_transform", m_Position);
    glBindVertexArray(m_VAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_Texture->getTexture());

    glDrawElements(GL_TRIANGLES, m_NumIndices, GL_UNSIGNED_INT, 0);
}