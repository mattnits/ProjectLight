#pragma once
#include "../../World//WorldObject.h"

class Texture;

class Land : public WorldObject {
    public:
        Land();
        Land(glm::vec3 position);
        ~Land();

        void Render();
        glm::vec3 GetPosition() { return m_Position; }
    private:
        const int m_VERTEX_COUNT = 128;
        const float m_SIZE = 10;
        void SetVertexArray();
        void SetShaders();
        Texture* m_Texture;
};
