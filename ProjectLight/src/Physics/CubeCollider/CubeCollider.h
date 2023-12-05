#pragma once
#include "../Collider.h"

class CubeCollider : Collider {
    public:
        CubeCollider();

        void CheckCollision();
        float GetVelocity() { return m_Velocity; }
        void SetCollision(bool col) { 
            m_Collision = col;
            m_Velocity = 0; 
        }
        bool HasCollision() { return m_Collision; }
};