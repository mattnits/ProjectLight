#pragma once
#include <array>
#include <vector>
#include "src/Objects/TextureAtlas.h"
#include <glm/glm.hpp>

class Texture;

struct ChunkCoord { int x, z; };

constexpr int CHUNK_SIZE_X = 3;
constexpr int CHUNK_SIZE_Y = 3;
constexpr int CHUNK_SIZE_Z = 3;

class Chunk {
	public:
		Chunk(ChunkCoord coord, std::vector<Texture>& textures);
		~Chunk();

		void draw(glm::mat4 mvp);

	private:
		std::array<BlockId, CHUNK_SIZE_X * CHUNK_SIZE_Y * CHUNK_SIZE_Z> m_BlockData;
		ChunkCoord m_ChunkCoord;
		std::vector<Texture> m_Textures;
};
