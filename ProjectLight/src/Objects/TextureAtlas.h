#pragma once

enum class Face : uint8_t { Front, Back, Left, Right, Top, Bottom };
enum class FaceId : uint16_t { Dirt, DirtGrass, Grass, Stone };
enum class BlockId : uint16_t { Grass, Dirt, Stone, Air };

struct TileCoord { uint16_t x, y; }; // tile indices, not UVs

struct BlockDef {
    TileCoord faceTile[6]; // indexed by Face
};

constexpr BlockDef BLOCK_DEFS[] = {
    // Grass
    BlockDef{{
        /*Front*/ {1, 0},
        /*Back*/ {1, 0},
        /*Left */ {1, 0},
        /*Right */ {1, 0},
        /*Bottom  */ {0, 0},
        /*Top*/{2, 0},
    }},
    // Dirt
    BlockDef{{
        {0,0},{0,0},{0,0},{0,0},{0,0},{0,0}
    }},
    // Stone
    BlockDef{{
        {3,0},{3,0},{3,0},{3,0},{3,0},{3,0}
    }},
    BlockDef{{
        {4,0},{4,0},{4,0},{4,0},{4,0},{4,0}
    }},
};

constexpr const BlockDef& getBlockDef(BlockId id) {
    return BLOCK_DEFS[static_cast<size_t>(id)];
}