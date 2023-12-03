#include "CubeCollider.h"
#include "../Physics.h"

CubeCollider::CubeCollider() {
    m_Collision = false;
    m_Velocity = 0.0f;
}

void CubeCollider::CheckCollision() {
    if (!m_Collision) {
        m_Velocity += GRAVITY * 0.0001;
    }
    else {
        m_Velocity = 0.0f;
    }
}