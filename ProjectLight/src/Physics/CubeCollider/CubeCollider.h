#pragma once
#include "../Collider.h"

class CubeCollider : Collider {
    public:
        CubeCollider();

        void CheckCollision();
        float GetVelocity() { return m_Velocity; }
};