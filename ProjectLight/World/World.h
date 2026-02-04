#pragma once
#include <vector>
#include <memory>
#include <GLFW/glfw3.h>

#include "src/Renderer/FirstPersonCamera/FirstPersonCamera.h"

class OldPlayer;
class KeyPressedEvent;
class Cube;
class Player;
class Chunk;
class Texture;

class World {
    public:
        World();
        ~World();

        void render(GLFWwindow* window);
        bool handleInput(KeyPressedEvent& e);
    private:
        //std::unique_ptr<Cube> m_Cube;
        std::unique_ptr<Player> m_Player;
        std::vector<Chunk> m_Chunks;
        FirstPersonCamera m_Camera;
        std::vector<Texture> m_Textures;
};