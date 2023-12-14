#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include <memory>

class Shader;
class VertexArray;

class DefaultTextureUI {
    public:
        DefaultTextureUI(glm::vec3 position, glm::vec3 size, glm::vec4 color);
        ~DefaultTextureUI();

        void Render(glm::mat4 mvp);
        void Render();
        
        glm::vec3 GetPosition() { return m_Position; }
       
    private:
        void SetVertexArray();
        void SetShaders();
        
        glm::vec3 m_Position;
        glm::vec3 m_Size;
        glm::vec4 m_Color;

        Shader* m_Shader;
        std::shared_ptr<VertexArray> m_VertexArray;
        float m_SizeRatio;
        int m_NumIndices;
        unsigned int m_VAO, m_VBO, m_EBO;

};
