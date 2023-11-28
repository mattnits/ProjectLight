#pragma once
#include "../../World//WorldObject.h"

class Cube : public WorldObject {
    public:
        Cube(glm::vec3 position, glm::vec3 size, glm::vec4 color);
        ~Cube();

        void Render();
    private:
        void SetVertexArray();
        void SetShaders();
};
