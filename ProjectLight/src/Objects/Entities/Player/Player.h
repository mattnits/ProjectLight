#pragma once
#include <GLFW/glfw3.h>

#include "../Entity.h"


class Player : public Entity {
    public:
        Player();
        ~Player();

        void render(GLFWwindow* window, glm::vec3 cameraOrientation);
        void setVertexArray();
        void setShaders();
        void checkCollision(std::vector<WorldObject*>);
        glm::vec3 getPosition() { return m_Position; }

    private:
        void checkInput(GLFWwindow* window, glm::vec3 cameraOrientation);
};