 #include <glad/glad.h>
#include "DefaultTextureUI.h"
#include "../../src/Renderer/Renderer.h"
#include "../../src/OpenGL/VertexArray.h"
#include "../../src/Shaders/Shader.h"
#include "../../src/Events/Events.h"
#include "../../Utils/Utils.cpp"
#include <vector>
#include <iostream>

DefaultTextureUI::DefaultTextureUI(glm::vec3 position, glm::vec2 size, glm::vec4 color) {
    m_Position = position;
    m_Color = color;
    m_Size = size;
    SetVertexArray();
    SetShaders();
}

DefaultTextureUI::~DefaultTextureUI() {
    delete m_Shader;
}

void DefaultTextureUI::SetVertexArray() {
    // float vertices[] = {
    //     1.0f,  1.0f, 0.0f,  // top right
    //     1.0f, -1.0f, 0.0f,  // bottom right
    //     -1.0f, -1.0f, 0.0f,  // bottom left
    //     -1.0f,  1.0f, 0.0f   // top left 
    // };
    float xUnitSize = 0.172f;
    float yUnitSize = 0.2f;
    float vertices[] = {
        xUnitSize * m_Size.x,  yUnitSize * m_Size.y, 0.0f,  // top right
        xUnitSize * m_Size.x,  -0.0f,                0.0f,  // bottom right
        -0.0f,                 -0.0f,                 0.0f,  // bottom left
        -0.0f,                 yUnitSize * m_Size.y, 0.0f   // top left 
    };

    std::vector<unsigned int> indices = {
        0, 1, 3, 
        1, 2, 3    
    };

    m_NumIndices = indices.size();

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_EBO);
    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(float) * m_NumIndices, indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,                  // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        3 * sizeof(float),  // stride
        (void*)0            // array buffer offset
    );
    
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
}

void DefaultTextureUI::SetShaders() {
    m_Shader = new Shader("DefaultTextureUI/DefaultTextureUI.vert", "DefaultTextureUI/DefaultTextureUI.frag");
    m_Shader->Bind();
}

void DefaultTextureUI::Render(glm::mat4 mvp) {
    m_Shader->Bind();
    m_Shader->UploadUniformMat4("MVP", mvp);
    m_Shader->UploadUniformVec4("a_color", m_Color);
    m_Shader->UploadUniformVec3("a_transform", m_Position);
    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, m_NumIndices, GL_UNSIGNED_INT, 0);
}

void DefaultTextureUI::Render() {
    m_Shader->Bind();
    glm::mat4 projection = glm::ortho(0.0f, 3.44f, 0.0f, 2.0f) * glm::mat4(1.0f);
    m_Shader->UploadUniformMat4("MVP", projection);
    m_Shader->UploadUniformVec4("a_color", m_Color);
    m_Shader->UploadUniformVec3("a_transform", m_Position);
    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, m_NumIndices, GL_UNSIGNED_INT, 0);
}