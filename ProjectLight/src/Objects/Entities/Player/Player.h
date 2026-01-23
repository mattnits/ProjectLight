#pragma once
#include "../Entity.h"
#include <GLFW/glfw3.h>

class Player : public Entity {
    public:
        Player();
        ~Player();

        void Render(GLFWwindow* window);
        void SetVertexArray();
        void SetShaders();
        void CheckCollision(std::vector<WorldObject*>);
        void CheckInput(GLFWwindow* window);
};