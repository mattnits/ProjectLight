#include "Player.h"
#include "src/Time/Time.h"
#include "src/Physics/CubeCollider/CubeCollider.h"

Player::Player() {
    m_Health = 100.0f;
    m_MaxHealth = 100.0f;
    m_MovementSpeed = 3.0f;
    m_Position = glm::vec3(0.0f, 0.0f, 0.0f);
    m_Color = glm::vec4(0.0f, 0.5f, 1.0f, 1.0f);
    m_Moving = false;
    m_Collider.reset(new CubeCollider());
}

Player::~Player() {
    m_Collider.release();
}

void Player::render(GLFWwindow* window) {
    checkInput(window);
}

void Player::setVertexArray() {
    
}

void Player::setShaders() {
    
}

void Player::checkCollision(std::vector<WorldObject*> objects) {
    
}

void Player::checkInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        m_Position.z -= m_MovementSpeed * Time::GetDeltaTime();
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        m_Position.x -= m_MovementSpeed * Time::GetDeltaTime();
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        m_Position.z += m_MovementSpeed * Time::GetDeltaTime();
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        m_Position.x += m_MovementSpeed * Time::GetDeltaTime();
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        m_Position.y += m_MovementSpeed * Time::GetDeltaTime();
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        m_Position.y -= m_MovementSpeed * Time::GetDeltaTime();

    // PrintPosition();
}