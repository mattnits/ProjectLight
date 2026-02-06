#include "Player.h"
#include "src/Time/Time.h"
#include "src/Physics/CubeCollider/CubeCollider.h"
#include <glm/geometric.hpp>

Player::Player() {
    m_Health = 100.0f;
    m_MaxHealth = 100.0f;
    m_MovementSpeed = 6.0f;
    m_Position = glm::vec3(0.0f, 0.0f, 0.0f);
    m_Color = glm::vec4(0.0f, 0.5f, 1.0f, 1.0f);
    m_Moving = false;
    m_Collider.reset(new CubeCollider());
}

Player::~Player() {
    m_Collider.release();
}

void Player::render(GLFWwindow* window, glm::vec3 cameraOrientation) {
    checkInput(window, cameraOrientation);
}

void Player::setVertexArray() {
    
}

void Player::setShaders() {
    
}

void Player::checkCollision(std::vector<WorldObject*> objects) {
    
}

void Player::checkInput(GLFWwindow* window, glm::vec3 cameraOrientation) {
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        m_Position.y += m_MovementSpeed * 5 * Time::GetDeltaTime();
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        m_Position.y -= m_MovementSpeed * 5 * Time::GetDeltaTime();

    glm::vec3 forward = glm::normalize(cameraOrientation);
    forward.y = 0.0f;
    if (glm::length(forward) < 0.0001f) {
        forward = glm::vec3(0,0,-1);
    }
    forward = glm::normalize(forward);

    glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0,1,0)));
    glm::vec3 move(0.0f);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        move += forward;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        move -= right;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        move -= forward;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        move += right;
    if (glm::length(move) > 0.0f) {
        move = glm::normalize(move);            // prevents faster diagonal
        m_Position += move * m_MovementSpeed * Time::GetDeltaTime();
    }

    // PrintPosition();
}