#pragma once
#include <vector>
#include <memory>
#include <GLFW/glfw3.h>

class WorldObject;
class DefaultTextureUI;
class Land;
class Player;
class Event;
class KeyPressedEvent;

class World {
    public:
        static void Init();
        static void Destroy();

        static void Render(GLFWwindow* window);
        static bool HandleInput(KeyPressedEvent& e);
    private:
        static std::vector<WorldObject*> m_WorldObjects;
        static Player* m_Player;
        static Land* m_Land;
};