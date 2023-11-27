#pragma once
#include "../../World//WorldObject.h"

class Tile : public WorldObject {
    public:
        Tile();
        Tile(glm::vec4 color, glm::vec3 position);
        ~Tile();

        void Render();
    private:
        void SetVertexArray();
        void SetShaders();
        glm::vec4 m_Color;
        bool m_Back;
        int m_NumIndices;
        unsigned int m_VAO, m_VBO, m_EBO;
};
