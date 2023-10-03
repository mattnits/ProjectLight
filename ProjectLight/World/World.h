#pragma once
#include <vector>

class WorldObject;

class World {
    public:
        static void Init();
        static void Destroy();
        static void CreateItems();
        static void Render();
    private:
        static std::vector<WorldObject*> *m_WorldObjects;
};