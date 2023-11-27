#pragma once
#include "../../World//WorldObject.h"

class Line : public WorldObject {
    public:
        Line(glm::vec3 start, glm::vec3 end, glm::vec4 color = {0.3f, 0.5f, 0.4f, 1.0f});
        Line(const Line &);
        ~Line();

        void Render();
    private:
        void SetVertexArray();
        void SetShaders();
        glm::vec4 m_Color;
        glm::vec3 m_Start;
        glm::vec3 m_End;
};
