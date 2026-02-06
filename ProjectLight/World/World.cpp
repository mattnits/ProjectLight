#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include "World.h"
#include "WorldObject.h"
#include "src/Objects/Cube/Cube.h"
#include "src/Renderer/Renderer.h"
#include "src/Events/KeyEvents.h"
#include "src/Objects/Entities/Player/Player.h"
#include "src/Objects/TextureAtlas.h"
#include "src/Objects/Chunk/Chunk.h"
#include "src/Objects/CubeMesh/CubeMesh.h"
#include "src/OpenGL/Texture.h"

World::World() {
    m_Camera = FirstPersonCamera();
    CubeMesh::Init();
    // m_Cube.reset(new Cube(getBlockDef(BlockId::Dirt), {0.0f, 0.0f, -3.0f}));
    m_Player.reset(new Player());
    m_Textures.push_back(Texture("Terrain.png"));
    m_Chunks.push_back(Chunk({0, 0}, m_Textures));
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
}

World::~World() {
    CubeMesh::Destroy();
    
}

void World::render(GLFWwindow* window) {
    if (DefaultRenderer::GetWireframeValue()) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

    m_Camera.checkCameraMovement(window);
    m_Player->render(window, m_Camera.getCameraOrientation());
    m_Camera.updateCamera(m_Player->getPosition());
    // m_Cube->render(m_Camera.getModelViewMatrix());
    m_Chunks[0].draw(m_Camera.getModelViewMatrix());
}

bool World::handleInput(KeyPressedEvent& e) {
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