#include <glad/glad.h>
#include <vector>
#include <iostream>
#include "Cube.h"
#include "src/Renderer/Renderer.h"
#include "src/OpenGL/VertexArray.h"
#include "src/Shaders/Shader.h"
#include "src/Events/Events.h"
#include "src/Objects/TextureAtlas.h"
#include "src/Objects/CubeMesh/CubeMesh.h"

Cube::Cube(BlockDef item, glm::vec3 position, std::vector<Texture>& textures) {
    m_itemFaces = item;
    m_Position = position;
    m_Textures = textures;
    // setVertexArray();
    setShaders();
    collider.reset(new CubeCollider());
}

Cube::~Cube() {
    // if (m_VAO) glDeleteVertexArrays(1, &m_VAO);
    // if (m_VBO) glDeleteBuffers(1, &m_VBO);
    // if (m_EBO) glDeleteBuffers(1, &m_EBO);
    delete m_Shader;
}

glm::vec4 Cube::getTextureItemCoords(TileCoord tile) {
    const int tilePx  = 16;
    const int atlasPx = 1024;

    const float du = tilePx / float(atlasPx);
    const float dv = tilePx / float(atlasPx);

    float u0 = tile.x * du;

    // Flip: convert "top-based y" into OpenGL bottom-based UVs
    float v1 = 1.0f - tile.y * dv;      // top edge of tile in UV
    float v0 = v1 - dv;                 // bottom edge of tile in UV

    float u1 = u0 + du;

    return glm::vec4(u0, v0, u1, v1);   // (u0,v0) bottom-left, (u1,v1) top-right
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
    m_Textures[0].bind();
    m_Shader->UploadUniformMat4("MVP", mvp);
    m_Shader->UploadUniformVec3("a_transform", m_Position);

    // Upload per-cube UVs
    glm::vec4 faceUVs[6] = {
        getTextureItemCoords(m_itemFaces.faceTile[static_cast<size_t>(Face::Front)]),
        getTextureItemCoords(m_itemFaces.faceTile[static_cast<size_t>(Face::Back)]), 
        getTextureItemCoords(m_itemFaces.faceTile[static_cast<size_t>(Face::Left)]),  
        getTextureItemCoords(m_itemFaces.faceTile[static_cast<size_t>(Face::Right)]), 
        getTextureItemCoords(m_itemFaces.faceTile[static_cast<size_t>(Face::Top)]),   
        getTextureItemCoords(m_itemFaces.faceTile[static_cast<size_t>(Face::Bottom)]),
    };
    m_Shader->UploadUniformVec4Array("u_FaceUVs", faceUVs, 6);

    CubeMesh::Bind();
    CubeMesh::Draw();
    CubeMesh::Unbind();
    m_Textures[0].unbind();
}