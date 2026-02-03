#pragma once
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"
#include <memory>
#include <vector>
#include "src/OpenGL/Texture.h"
#include "src/Objects/TextureAtlas.h"

class WorldObject {
    public:
        Shader GetShader() { return *m_Shader; }
        void virtual render() {}
        void virtual setVertexArray() {}
        void virtual setShaders() {}
        void virtual checkCollision(std::vector<WorldObject*>) {}
        void virtual checkInput() {}
        glm::vec3 virtual getPosition() { return m_Position;  }

    protected:
        Shader* m_Shader;
        std::unique_ptr<Texture> m_Texture;
        std::unique_ptr<Texture> m_TopTexture;
        std::shared_ptr<VertexArray> m_VertexArray;
        glm::vec3 m_Position;
        float m_SizeRatio;
        int m_NumIndices;
        unsigned int m_VAO, m_VBO, m_EBO;
        BlockDef m_itemFaces;
};