#pragma once
#include <vector>

class WorldObject;

class Grid {
    public:
        Grid(int size);
        ~Grid();

        std::vector<WorldObject*>* GetGridObjects() { return m_GridObjects; }
        
    private:
        std::vector<WorldObject*> *m_GridObjects;
        int m_Size;
        
};

