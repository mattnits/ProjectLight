#include <glad/glad.h>

#include "World.h"
#include "WorldObject.h"
#include "../src/Objects/Hexagon/Hexagon.h"
#include "../src/Objects/Tile/Tile.h"
#include "../src/Objects/Cube/Cube.h"
#include "../src/Objects/Line/Line.h"
#include "../src/Objects/Triangle/Triangle.h"
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"
#include "../src/Renderer/Renderer.h"
#include "./WorldReader/WorldReader.h"
#include <filesystem>
#include "../UI/DefaultTextureUI/DefaultTextureUI.h"
#include <memory>

World::World() {}

void World::Destroy() {
    for ( std::vector<WorldObject*>::iterator i = m_WorldObjects.begin(); i != m_WorldObjects.end(); ++i ) {
        delete *i;
    }
    delete m_Player;
    m_WorldObjects.clear(); 
}

void World::CreateItems() {
    // m_WorldObjects.push_back(new Line( glm::vec3( 0.0f, 0.0f, 0.0f ), glm::vec3( 2.0f, 0.0f, 0.0f ), glm::vec4(1.0f, 0.0f, 0.0f, 1.0f ) ) );
    // m_WorldObjects.push_back(new Line( glm::vec3( 0.0f, 0.0f, 0.0f ), glm::vec3( 0.0f, 2.0f, 0.0f ), glm::vec4(0.0f, 1.0f, 0.0f, 1.0f ) ) );
    // m_WorldObjects.push_back( new Tile(glm::vec4(0.91f, 1.0f, 0.196f, 1.0f), glm::vec3(-0.5f, 0.0f, -0.75f)) );
    // m_WorldObjects.push_back( new Tile(glm::vec4(0.91f, 1.0f, 0.196f, 1.0f), glm::vec3(0.5f, 0.0f, -0.75f)) );
    // m_WorldObjects.push_back( new Tile(glm::vec4(0.91f, 0.0f, 0.196f, 1.0f), glm::vec3(0.0f, 0.0f, 0.0f)) );
    m_WorldObjects.push_back( new Tile(glm::vec4(0.91f, 0.0f, 0.196f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f)) );
    m_Player = new Cube( glm::vec3(0.0f, 2.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec4(0.0f, 0.0f, 1.0f, 1.0f) );
}

void World::Render() {
    if (Renderer::GetWireframeValue()) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    for (auto obj = m_WorldObjects.cbegin(); obj != m_WorldObjects.cend(); ++obj) {
        (*obj)->Render();
    }

    m_Player->CheckInput();
    m_Player->CheckCollision(m_WorldObjects);
    m_Player->Render();
}