#pragma once
#include <vector>
#include <memory>

class WorldObject;
class DefaultTextureUI;
class Land;
class Player;

class World {
    public:
        static void Init();
        static void Destroy();

        static void Render();
    private:
        static std::vector<WorldObject*> m_WorldObjects;
        static Player* m_Player;
        static Land* m_Land;
};