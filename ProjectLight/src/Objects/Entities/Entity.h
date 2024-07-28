#pragma once
#include <memory>
#include <glm/glm.hpp>
#include <vector>

class CubeCollider;
class Shader;
class WorldObject;

class Entity {
    public:
        void virtual Render() {}
        void virtual SetVertexArray() {}
        void virtual SetShaders() {}
        void virtual CheckCollision(std::vector<WorldObject*>) {}
        void virtual CheckInput() {}

    protected:
        float m_Health;
        float m_MaxHealth;
        float m_MovementSpeed;
        float m_MaxMovementSpeed;
        float m_Acceleration;
        std::unique_ptr<CubeCollider> m_Collider;

        Shader* m_Shader;
        glm::vec3 m_Position;
        glm::vec4 m_Color;
        int m_NumIndices;
        unsigned int m_VAO, m_VBO, m_EBO;
        bool m_Moving;


};