#include <glad/glad.h>

#include "World.h"
#include "WorldObject.h"
#include "../src/Objects/Hexagon/Hexagon.h"
#include "../src/Objects/Cube.h"
#include "../src/Objects/Line/Line.h"
#include "../src/Objects/Triangle/Triangle.h"
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"
#include "../src/Renderer/Renderer.h"

std::vector<WorldObject*>* World::m_WorldObjects = nullptr;

void World::Destroy() {
    for ( int i = 0; i < m_WorldObjects->size(); i++) {       
        delete m_WorldObjects->at(i);    
    }    
    m_WorldObjects->clear(); 
}

void World::Init() {
    World::m_WorldObjects = new std::vector<WorldObject*>();
}

void World::CreateItems() {
    // m_WorldObjects->push_back(new Line());
    // m_WorldObjects->push_back(new Triangle());
    // m_WorldObjects->push_back(new Cube());
    m_WorldObjects->push_back(new Hexagon());
}

void World::Render() {
    if (Renderer::GetWireframeValue()) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    for (auto obj = m_WorldObjects->cbegin(); obj != m_WorldObjects->cend(); ++obj) {
        (*obj)->Render();
    }
}