#pragma once
#include <vector>
#include <memory>
#include <GLFW/glfw3.h>

#include "src/Renderer/FirstPersonCamera/FirstPersonCamera.h"

class OldPlayer;
class KeyPressedEvent;
class Cube;
class Player;

class World {
    public:
        World();
        ~World();

        void render(GLFWwindow* window);
        bool handleInput(KeyPressedEvent& e);
    private:
        // static std::vector<WorldObject*> m_WorldObjects;
        // static Player* m_Player;
        std::unique_ptr<Cube> m_Cube;
        std::unique_ptr<Player> m_Player;
        FirstPersonCamera m_Camera;
};