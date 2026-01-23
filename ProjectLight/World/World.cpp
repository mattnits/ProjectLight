#include <glad/glad.h>

#include "World.h"
#include "WorldObject.h"
#include "src/Objects/Hexagon/Hexagon.h"
#include "src/Objects/Tile/Tile.h"
#include "src/Objects/Cube/Cube.h"
#include "src/Objects/Line/Line.h"
#include "src/Objects/Triangle/Triangle.h"
#include "src/Objects/Land/Land.h"
#include "src/OpenGL/VertexArray.h"
#include "src/Shaders/Shader.h"
#include "src/Objects/Entities/Player/Player.h"
#include "src/Renderer/Renderer.h"
#include "src/Events/KeyEvents.h"
#include "../UI/DefaultTextureUI/DefaultTextureUI.h"
#include "./WorldReader/WorldReader.h"
#include <filesystem>
#include <memory>
#include <GLFW/glfw3.h>

std::vector<WorldObject*> World::m_WorldObjects;
Player* World::m_Player;
Land* World::m_Land;

void World::Init() {
    // m_WorldObjects.push_back( new Tile(glm::vec4(0.91f, 1.0f, 0.196f, 1.0f), glm::vec3(-0.5f, 0.0f, -0.75f)) );
    // m_WorldObjects.push_back( new Tile(glm::vec4(0.91f, 1.0f, 0.196f, 1.0f), glm::vec3(0.5f, 0.0f, -0.75f)) );
    m_WorldObjects.push_back( new Tile(glm::vec4(0.91f, 0.0f, 0.196f, 1.0f), glm::vec3(0.0f, 0.0f, 0.0f)) );
    // m_WorldObjects.push_back( new Tile(glm::vec4(0.91f, 0.0f, 0.196f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f)) );
    // m_Player = new Cube( glm::vec3(0.0f, 2.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec4(0.0f, 0.0f, 1.0f, 1.0f) );
    m_Player = new Player();
    m_Land = new Land( glm::vec3(0.0f, 0.0f, 0.0f) );
}

void World::Destroy() {
    for ( std::vector<WorldObject*>::iterator i = m_WorldObjects.begin(); i != m_WorldObjects.end(); ++i ) {
        delete *i;
    }
    delete m_Player;
    delete m_Land;
    m_WorldObjects.clear(); 
}

void World::Render(GLFWwindow* window) {
    if (DefaultRenderer::GetWireframeValue()) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    // for (auto obj = m_WorldObjects.cbegin(); obj != m_WorldObjects.cend(); ++obj) {
    //     (*obj)->Render();
    // }
    m_Land->Render();

    // m_Player->CheckCollision(m_WorldObjects);
    m_Player->Render(window);
}

bool World::HandleInput(KeyPressedEvent& e) {
    int key = e.GetKeyCode();
    // m_Player->CheckInput(key);
    
    // ================== DEBUG ================== //
    if (key == GLFW_KEY_LEFT_CONTROL && !e.IsRepeat()) {
		bool value = DefaultRenderer::GetWireframeValue();
		std::cout << !value << "\n";
        DefaultRenderer::SetWireframeValue(!value);
	}

    return true;
}