#pragma once
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"

class WorldObject {
    public:
        WorldObject(Shader* shader, VertexArray* vertexArray);
        ~WorldObject();

        VertexArray GetVertexArray() { return *m_VertexArray; }
        Shader GetShader() { return *m_Shader; }

    private:
        Shader* m_Shader;
        VertexArray* m_VertexArray;
};