#pragma once
#include <vector>
#include <memory>

class WorldObject;
class DefaultTextureUI;
class Land;
class Player;

class World {
    public:
        World();
        void Destroy();
        void CreateItems();
        void Render();
    private:
        std::vector<WorldObject*> m_WorldObjects;
        Player* m_Player;
        Land* m_Land;
};