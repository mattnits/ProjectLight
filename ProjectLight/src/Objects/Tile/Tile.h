#pragma once
#include "../../World//WorldObject.h"

class Tile : public WorldObject {
    public:
        Tile();
        Tile(glm::vec4 color, bool back);
        ~Tile();

        void Render();
    private:
        void SetVertexArray();
        void SetShaders();
        glm::vec4 m_Color;
        bool m_Back;
        int m_NumIndices;
};
