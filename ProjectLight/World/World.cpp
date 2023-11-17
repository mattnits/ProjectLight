#include <glad/glad.h>

#include "World.h"
#include "WorldObject.h"
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"
#include "../src/Renderer/Renderer.h"

std::vector<WorldObject*>* World::m_WorldObjects = nullptr;

void World::Destroy() {
    for (int i = 0; i < m_WorldObjects->size(); i++) {       
        delete m_WorldObjects->at(i);    
    }    
    m_WorldObjects->clear(); 
}

void World::Init() {
    World::m_WorldObjects = new std::vector<WorldObject*>();
}

void World::CreateItems() {
    // VertexArray* va = new VertexArray();
    // m_WorldObjects->push_back(new WorldObject(new Shader("Cube/Cube.vert", "Cube/Cube.frag"), va));


    glm::vec3 tempArr[] = { {0,0,0}, {1,0,0} };
    VertexArray* va2 = new VertexArray(tempArr, false);
    m_WorldObjects->push_back(new WorldObject(new Shader("Grid/Grid.vert", "Grid/Grid.frag"), va2));
}

void World::Render() {
    for (auto obj = m_WorldObjects->cbegin(); obj != m_WorldObjects->cend(); ++obj) {
        Renderer::RenderWorldObject(*obj);
    }
}