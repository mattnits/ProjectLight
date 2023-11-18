#pragma once
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"

class WorldObject {
    public:
        VertexArray GetVertexArray() { return *m_VertexArray; }
        Shader GetShader() { return *m_Shader; }
        void virtual Render() {}
        void virtual SetVertexArray() {}
        void virtual SetShaders() {}

    protected:
        Shader* m_Shader;
        VertexArray* m_VertexArray;
};