#pragma once
#include <vector>
#include <memory>

class WorldObject;
class DefaultTextureUI;
class Land;

class World {
    public:
        World();
        void Destroy();
        void CreateItems();
        void Render();
    private:
        std::vector<WorldObject*> m_WorldObjects;
        WorldObject* m_Player;
        Land* m_Land;

};