#include "Chunk.h"
#include "src/Objects/Cube/Cube.h"
#include "src/OpenGL/Texture.h"

Chunk::Chunk(ChunkCoord coord, std::vector<Texture>& textures) {
    m_BlockData.fill(BlockId::Grass);
    m_ChunkCoord = coord;
    m_Textures = textures;
}

Chunk::~Chunk() {
    
}

void Chunk::draw(glm::mat4 mvp) {
    for (size_t i = 0; i < m_BlockData.size(); ++i) {
        BlockId blockId = m_BlockData[i];
        glm::vec3 blockPosition;
        blockPosition.x = (i % CHUNK_SIZE_X) + (m_ChunkCoord.x * CHUNK_SIZE_X);
        blockPosition.y = (i / (CHUNK_SIZE_X * CHUNK_SIZE_Z)) % CHUNK_SIZE_Y;
        blockPosition.z = (i / CHUNK_SIZE_X) % CHUNK_SIZE_Z + (m_ChunkCoord.z * CHUNK_SIZE_Z) - 3.0f;
        std::cout << "Block Position: " << blockPosition.x << ", " << blockPosition.y << ", " << blockPosition.z << "\n";

        Cube cube(getBlockDef(blockId), blockPosition, m_Textures);
        cube.render(mvp);
    }
}