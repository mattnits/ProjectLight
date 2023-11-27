#pragma once
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"
#include <memory>

class WorldObject {
    public:
        Shader GetShader() { return *m_Shader; }
        void virtual Render() {}
        void virtual SetVertexArray() {}
        void virtual SetShaders() {}

    protected:
        Shader* m_Shader;
        std::shared_ptr<VertexArray> m_VertexArray;
        glm::vec3 m_Position;
        float m_SizeRatio;
};