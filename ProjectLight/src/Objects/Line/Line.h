#pragma once
#include "../../World//WorldObject.h"

class Line : public WorldObject {
    public:
        Line(glm::vec3 start, glm::vec3 end, bool test, glm::vec4 color = {0.3f, 0.5f, 0.4f, 1.0f});
        ~Line();

        void Render();
    private:
        void SetVertexArray(glm::vec3 start, glm::vec3 end);
        void SetShaders();
        glm::vec4 m_Color;
};
