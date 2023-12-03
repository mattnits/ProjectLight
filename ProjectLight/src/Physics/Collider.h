#pragma once

class Collider {
    public:
        float virtual GetVelocity();
    protected:
        float m_Velocity;
        bool m_Collision;
        bool m_isStatic;
};