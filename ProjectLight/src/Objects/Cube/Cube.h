#pragma once
#include "../../World//WorldObject.h"
#include "../../Physics/CubeCollider/CubeCollider.h"
#include <memory>

class Cube : public WorldObject {
    public:
        Cube(glm::vec3 position, glm::vec3 size, glm::vec4 color);
        ~Cube();

        void render(glm::mat4 mvp);
        void checkCollision(std::vector<WorldObject*> objects);
        
        glm::vec3 getPosition() { return m_Position; }
       
    private:
        void setVertexArray();
        void setShaders();
        std::unique_ptr<CubeCollider> collider;
};
