#pragma once
#include "../../World//WorldObject.h"

class Line : public WorldObject {
    public:
        Line();
        ~Line();

        void Render();
    private:
        void SetVertexArray();
        void SetShaders();
};
