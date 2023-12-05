#pragma once
#include "../Collider.h"

class TileCollider : Collider {
    public:
        TileCollider();

        void CheckCollision();
};