#pragma once
#include "../Entity.h"

class Player : public Entity {
    public:
        Player();
        ~Player();

        void Render();
        void SetVertexArray();
        void SetShaders();
        void CheckCollision(std::vector<WorldObject*>);
        void CheckInput(int key);
};