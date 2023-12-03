#pragma once

class Collider {
    public:
        float virtual GetVelocity() { return 0.0f; }
    protected:
        float m_Velocity;
        bool m_Collision;
        bool m_isStatic;
};