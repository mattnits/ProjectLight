#pragma once
#include <vector>

class WorldObject;

class World {
    public:
        World();
        void Destroy();
        void CreateItems();
        void Render();
    private:
        std::vector<WorldObject*> m_WorldObjects;
};