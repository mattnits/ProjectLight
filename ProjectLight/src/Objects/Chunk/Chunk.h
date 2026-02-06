#pragma once
#include <array>
#include <vector>
#include <memory>
#include "src/Objects/TextureAtlas.h"
#include <glm/glm.hpp>

class Texture;
class Cube;
class Shader;

struct ChunkCoord { int x, z; };

constexpr int CHUNK_SIZE_X = 3;
constexpr int CHUNK_SIZE_Y = 3;
constexpr int CHUNK_SIZE_Z = 3;

// Cube face vertex positions (relative to block origin)
const float faceVertices[6][4][3] = {
    // -Z (Back)
    {{0,0,0},{1,0,0},{1,1,0},{0,1,0}},
    // +Z (Front)
    {{1,0,1},{0,0,1},{0,1,1},{1,1,1}},
    // -X (Left)
    {{0,0,1},{0,0,0},{0,1,0},{0,1,1}},
    // +X (Right)
    {{1,0,0},{1,0,1},{1,1,1},{1,1,0}},
    // -Y (Bottom)
    {{0,0,1},{1,0,1},{1,0,0},{0,0,0}},
    // +Y (Top)
    {{0,1,0},{1,1,0},{1,1,1},{0,1,1}}
};
// Normals for each face
const float faceNormals[6][3] = {
    { 0,  0, -1}, // -Z
    { 0,  0,  1}, // +Z
    {-1,  0,  0}, // -X
    { 1,  0,  0}, // +X
    { 0, -1,  0}, // -Y
    { 0,  1,  0}  // +Y
};

// Neighbor direction offsets (must match face order: -Z, +Z, -X, +X, -Y, +Y)
const int faceDirs[6][3] = {
    { 0,  0, -1}, // -Z (Back)
    { 0,  0,  1}, // +Z (Front)
    {-1,  0,  0}, // -X (Left)
    { 1,  0,  0}, // +X (Right)
    { 0, -1,  0}, // -Y (Bottom)
    { 0,  1,  0}  // +Y (Top)
};
// UVs for each face (simple quad)
const float faceUVs[4][2] = {
    {0, 0}, {1, 0}, {1, 1}, {0, 1}
};

class Chunk {
    public:
        Chunk(ChunkCoord coord, std::vector<Texture>& textures);
        ~Chunk();

        void draw(glm::mat4 mvp);
		void updateBlock(int x, int y, int z, BlockId newId); // For breaking/placing blocks
        

    private:
        std::array<BlockId, CHUNK_SIZE_X * CHUNK_SIZE_Y * CHUNK_SIZE_Z> m_BlockData;
        ChunkCoord m_ChunkCoord;
        std::vector<Texture> m_Textures;
        std::vector<std::shared_ptr<Cube>> m_Cubes;

		std::vector<float> m_Vertices;
		std::vector<unsigned int> m_Indices;
		unsigned int m_VAO = 0, m_VBO = 0, m_EBO = 0;
		size_t m_IndexCount = 0;
        std::shared_ptr<Shader> m_Shader;

		void generateMesh();
		void addFace(std::vector<float>& vertices, std::vector<unsigned int>& indices, int x, int y, int z, int face, unsigned int& indexOffset);
		glm::vec4 getTextureItemCoords(TileCoord tile);

};