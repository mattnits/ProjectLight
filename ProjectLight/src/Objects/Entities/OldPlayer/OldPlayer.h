#pragma once
#include "../Entity.h"
#include <GLFW/glfw3.h>

class OldPlayer : public Entity {
    public:
        OldPlayer();
        ~OldPlayer();

        void Render(GLFWwindow* window);
        void SetVertexArray();
        void SetShaders();
        void CheckCollision(std::vector<WorldObject*>);
        void CheckInput(GLFWwindow* window);
};