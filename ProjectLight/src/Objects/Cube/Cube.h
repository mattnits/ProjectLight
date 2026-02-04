#pragma once
#include "../../World//WorldObject.h"
#include "../../Physics/CubeCollider/CubeCollider.h"
#include "src/Objects/TextureAtlas.h"
#include <memory>

class Cube : public WorldObject {
    public:
        Cube(BlockDef item, glm::vec3 position, std::vector<Texture>& textures);
        ~Cube();

        void render(glm::mat4 mvp);
        void checkCollision(std::vector<WorldObject*> objects);
        glm::vec4 getTextureItemCoords(TileCoord itemCoords);
        
        glm::vec3 getPosition() { return m_Position; }
       
    private:
        void setVertexArray();
        void setShaders();
        std::unique_ptr<CubeCollider> collider;
};
