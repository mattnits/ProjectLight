#pragma once
#include "../../World//WorldObject.h"
#include "../../Physics/CubeCollider/CubeCollider.h"
#include <memory>

class Cube : public WorldObject {
    public:
        Cube(glm::vec3 position, glm::vec3 size, glm::vec4 color);
        ~Cube();

        void Render();
        void CheckCollision(std::vector<WorldObject*> objects);
        void CheckInput();
        
        glm::vec3 GetPosition() { return m_Position; }
       
    private:
        void SetVertexArray();
        void SetShaders();
        std::unique_ptr<CubeCollider> collider;
};
