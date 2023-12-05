#pragma once
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"
#include <memory>
#include <vector>

class WorldObject {
    public:
        Shader GetShader() { return *m_Shader; }
        void virtual Render() {}
        void virtual SetVertexArray() {}
        void virtual SetShaders() {}
        void virtual CheckCollision(std::vector<WorldObject*>) {}
        void virtual CheckInput() {}
        glm::vec3 virtual GetPosition() { return m_Position;  }

    protected:
        Shader* m_Shader;
        std::shared_ptr<VertexArray> m_VertexArray;
        glm::vec3 m_Position;
        glm::vec3 m_Size;
        float m_SizeRatio;
        glm::vec4 m_Color;
        int m_NumIndices;
        unsigned int m_VAO, m_VBO, m_EBO;
};