#include <glad/glad.h>
#include "Cube.h"
#include "src/Renderer/Renderer.h"
#include "src/OpenGL/VertexArray.h"
#include "src/Shaders/Shader.h"
#include "src/Events/Events.h"
#include "src/Objects/TextureAtlas.h"
#include <vector>
#include <iostream>

Cube::Cube(int item, glm::vec3 position, int topItem) {
    setVertexArray();
    setShaders();
    m_itemId = item;
    m_topItemId = topItem;
    m_Position = position;
    m_Texture.reset(new Texture("Terrain.png"));
    collider.reset(new CubeCollider());
}

Cube::~Cube() {
    delete m_Shader;
    m_Texture.release();
}

glm::vec4 Cube::getTextureItemCoords() {
    // Assuming each texture item is 16x16 pixels in a 256x256 texture atlas
    const int itemSize = 16;
    const int atlasSize = 1024;

    int itemsPerRow = atlasSize / itemSize;

    int xIndex = m_itemId % itemsPerRow;
    int yIndex = m_itemId / itemsPerRow;

    float u = static_cast<float>(xIndex * itemSize) / atlasSize;
    float v = 1 - static_cast<float>(yIndex * itemSize) / atlasSize;

    return glm::vec4(u, v, u + static_cast<float>(itemSize) / atlasSize, v - static_cast<float>(itemSize) / atlasSize);
}

void Cube::setVertexArray() {
    // 24 vertices (4 per face * 6 faces), each with position (x, y, z) and tex coords (u, v)
    glm::vec4 texCoords = getTextureItemCoords();
    std::cout << "Texture Coords for item " << m_itemId << ": " << texCoords.x << ", " << texCoords.y << ", " << texCoords.z << ", " << texCoords.w << std::endl;
    float vertices[] = {
        // Front face
        0.0f, 0.0f, 1.0f,  texCoords.x, texCoords.y, // 0
        1.0f, 0.0f, 1.0f,  texCoords.z, texCoords.y, // 1
        1.0f, 1.0f, 1.0f,  texCoords.z, texCoords.w, // 2
        0.0f, 1.0f, 1.0f,  texCoords.x, texCoords.w, // 3
        // Back face
        1.0f, 0.0f, 0.0f,  texCoords.x, texCoords.y, // 4
        0.0f, 0.0f, 0.0f,  texCoords.z, texCoords.y, // 5
        0.0f, 1.0f, 0.0f,  texCoords.z, texCoords.w, // 6
        1.0f, 1.0f, 0.0f,  texCoords.z, texCoords.w, // 7
        // Left face
        0.0f, 0.0f, 0.0f,  texCoords.x, texCoords.y , // 8
        0.0f, 0.0f, 1.0f,  texCoords.z, texCoords.y , // 9
        0.0f, 1.0f, 1.0f,  texCoords.z, texCoords.w, // 10
        0.0f, 1.0f, 0.0f,  texCoords.x, texCoords.w, // 11
        // Right face
        1.0f, 0.0f, 1.0f,  texCoords.x, texCoords.y, // 12
        1.0f, 0.0f, 0.0f,  texCoords.z, texCoords.y, // 13
        1.0f, 1.0f, 0.0f,  texCoords.z, texCoords.w, // 14
        1.0f, 1.0f, 1.0f,  texCoords.x, texCoords.w, // 15
        // Top face
        0.0f, 1.0f, 1.0f,  texCoords.x, texCoords.y, // 16
        1.0f, 1.0f, 1.0f,  texCoords.z, texCoords.y, // 17
        1.0f, 1.0f, 0.0f,  texCoords.z, texCoords.w, // 18
        0.0f, 1.0f, 0.0f,  texCoords.x, texCoords.w, // 19
        // Bottom face
        0.0f, 0.0f, 0.0f,  texCoords.x, texCoords.y, // 20
        1.0f, 0.0f, 0.0f,  texCoords.z, texCoords.y, // 21
        1.0f, 0.0f, 1.0f,  texCoords.z, texCoords.w, // 22
        0.0f, 0.0f, 1.0f,  texCoords.x, texCoords.w,  // 23
    };

    std::vector<unsigned int> indices = {
        // Front face
        0, 1, 2,  2, 3, 0,
        // Back face
        4, 5, 6,  6, 7, 4,
        // Left face
        8, 9,10, 10,11, 8,
        // Right face
       12,13,14, 14,15,12,
        // Top face
       16,17,18, 18,19,16,
        // Bottom face
       20,21,22, 22,23,20
    };

    m_NumIndices = indices.size();

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_EBO);
    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 24 * 5, vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * m_NumIndices, indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(
        0,                  // attribute 0. Must match the layout in the shader.
        3,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        5 * sizeof(float),  // stride
        (void*)0            // array buffer offset
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1,                  // attribute 1
        2,                  // size
        GL_FLOAT,           // type
        GL_FALSE,           // normalized?
        5 * sizeof(float),  // stride
        (void*)(3 * sizeof(float)) // array buffer offset
    );
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Cube::setShaders() {
    m_Shader = new Shader("Cube/Cube.vert", "Cube/Cube.frag");
    m_Shader->Bind();
}

void Cube::checkCollision(std::vector<WorldObject*> objects) {
    collider->CheckCollision();
    for (auto obj = objects.cbegin(); obj != objects.cend(); ++obj) {
        if ( (*obj)->getPosition().x == m_Position.x && (*obj)->getPosition().z == m_Position.z
            && (*obj)->getPosition().y < m_Position.y && (*obj)->getPosition().y >= (m_Position.y + collider->GetVelocity()) ) {
            collider->SetCollision(true);
            m_Position.y == (*obj)->getPosition().y;
            break;
        } else if (collider->HasCollision()) {
            collider->SetCollision(false);  
        }
    }
    
    m_Position.y += collider->GetVelocity();
}

void Cube::render(glm::mat4 mvp) {
    m_Shader->Bind();
    m_Texture->bind();
    m_Shader->UploadUniformMat4("MVP", mvp);
    m_Shader->UploadUniformVec3("a_transform", m_Position);
    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, m_NumIndices, GL_UNSIGNED_INT, 0);
    m_Texture->unbind();
}