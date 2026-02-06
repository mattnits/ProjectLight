#include "Chunk.h"
#include "src/OpenGL/Texture.h"
#include "src/Shaders/Shader.h"
#include <glad/glad.h>

const glm::vec2 corners[4] = {
    {0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}
};

Chunk::Chunk(ChunkCoord coord, std::vector<Texture>& textures) {
    m_ChunkCoord = coord;
    m_Textures = textures;
    m_BlockData.fill(BlockId::Grass);
    m_Shader.reset(new Shader("Cube/Cube.vert", "Cube/Cube.frag"));
    m_Shader->Bind();
    generateMesh();
}

Chunk::~Chunk() = default;

void Chunk::draw(glm::mat4 mvp) {
    m_Shader->Bind();
    m_Textures[0].bind(true);
    m_Shader->UploadUniformMat4("MVP", mvp);

    glm::vec4 faceUVs[6];
    const BlockDef& def = getBlockDef(BlockId::Grass);
    for (int f = 0; f < 6; ++f)
        faceUVs[f] = getTextureItemCoords(def.faceTile[f]);
    m_Shader->UploadUniformVec4Array("u_FaceUVs", faceUVs, 6);

    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_IndexCount), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
    m_Textures[0].unbind();
}

void Chunk::generateMesh() {
    m_Vertices.clear();
    m_Indices.clear();
    unsigned int indexOffset = 0;

    for (int x = 0; x < CHUNK_SIZE_X; ++x)
    for (int y = 0; y < CHUNK_SIZE_Y; ++y)
    for (int z = 0; z < CHUNK_SIZE_Z; ++z) {
        int idx = x + CHUNK_SIZE_X * (y + CHUNK_SIZE_Y * z);
        BlockId id = m_BlockData[idx];
        if (id == BlockId::Air) continue;

        for (int f = 0; f < 6; ++f) {
            int nx = x + faceDirs[f][0];
            int ny = y + faceDirs[f][1];
            int nz = z + faceDirs[f][2];

            bool neighborSolid = false;
            if (nx >= 0 && nx < CHUNK_SIZE_X &&
                ny >= 0 && ny < CHUNK_SIZE_Y &&
                nz >= 0 && nz < CHUNK_SIZE_Z) {
                int nidx = nx + CHUNK_SIZE_X * (ny + CHUNK_SIZE_Y * nz);
                neighborSolid = (m_BlockData[nidx] != BlockId::Air);
            }
            if (neighborSolid) continue;
            addFace(m_Vertices, m_Indices, x, y, z, f, indexOffset);
        }
    }

    if (m_VAO == 0) {
        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);
        glGenBuffers(1, &m_EBO);
    }
    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, m_Vertices.size() * sizeof(float), m_Vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_Indices.size() * sizeof(unsigned int), m_Indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0); // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float))); // faceIndex
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(4 * sizeof(float))); // corner
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
    m_IndexCount = m_Indices.size();
}

void Chunk::updateBlock(int x, int y, int z, BlockId newId) {
    int idx = x + CHUNK_SIZE_X * (y + CHUNK_SIZE_Y * z);
    m_BlockData[idx] = newId;
    generateMesh();
}

void Chunk::addFace(std::vector<float>& vertices, std::vector<unsigned int>& indices,
                    int x, int y, int z, int face, unsigned int& indexOffset) {
    int worldY = 0 - y;
    for (int i = 0; i < 4; ++i) {
        vertices.push_back(x + faceVertices[face][i][0]);
        vertices.push_back(worldY + faceVertices[face][i][1]);
        vertices.push_back(z + faceVertices[face][i][2]);
        vertices.push_back(static_cast<float>(face));
        vertices.push_back(corners[i].x);
        vertices.push_back(corners[i].y);
    }
    indices.push_back(indexOffset + 0);
    indices.push_back(indexOffset + 1);
    indices.push_back(indexOffset + 2);
    indices.push_back(indexOffset + 2);
    indices.push_back(indexOffset + 3);
    indices.push_back(indexOffset + 0);
    indexOffset += 4;
}

glm::vec4 Chunk::getTextureItemCoords(TileCoord tile) {
    const int tilePx  = 16;
    const int atlasPx = 1024;
    const float du = tilePx / float(atlasPx);
    const float dv = tilePx / float(atlasPx);
    float u0 = tile.x * du;
    float v1 = 1.0f - tile.y * dv;
    float v0 = v1 - dv;
    float u1 = u0 + du;
    return glm::vec4(u0, v0, u1, v1);
}