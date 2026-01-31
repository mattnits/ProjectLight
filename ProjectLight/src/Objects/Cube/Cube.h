#pragma once
#include "../../World//WorldObject.h"
#include "../../Physics/CubeCollider/CubeCollider.h"
#include <memory>

class Cube : public WorldObject {
    public:
        Cube(int item, glm::vec3 position, int topItem = -1);
        ~Cube();

        void render(glm::mat4 mvp);
        void checkCollision(std::vector<WorldObject*> objects);
        glm::vec4 getTextureItemCoords();
        
        glm::vec3 getPosition() { return m_Position; }
       
    private:
        void setVertexArray();
        void setShaders();
        std::unique_ptr<CubeCollider> collider;
};
