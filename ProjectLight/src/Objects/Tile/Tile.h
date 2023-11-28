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
};
