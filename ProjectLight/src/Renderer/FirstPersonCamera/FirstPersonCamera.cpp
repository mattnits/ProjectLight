#include <glad/glad.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtx/vector_angle.hpp>
#include <iostream>
#include <GLFW/glfw3.h>

#include "src/Logs/Logs.h"
#include "src/Window/ProjectWindow.h"

#include "FirstPersonCamera.h"
// #include <glm/gtx/string_cast.hpp> // FOR DEBUGGING

FirstPersonCamera::FirstPersonCamera() {
    m_projectionMatrix = glm::mat4(1.0f);
    m_viewMatrix = glm::mat4(1.0f);
    // m_modelMatrix = glm::mat4(1.0f);
    m_cameraPosition = glm::vec3(0.0f, 0.0f, 0.0f);
    m_cameraOrientation = glm::vec3(0.0f, 0.0f, -1.0f);

    m_projectionMatrix = glm::perspective(glm::radians(45.0f), (float)16/9, 0.1f, 100.0f); // TODO: Config
    // glm::mat4 transform = glm::translate(glm::mat4(1.0f), m_cameraPosition) * glm::rotate(glm::mat4(1.0f), 0.0f, glm::vec3(0, 1, 0));
    // m_viewMatrix = glm::inverse(transform);
    m_viewMatrix = glm::lookAt(m_cameraPosition, m_cameraPosition + m_cameraOrientation, glm::vec3(0, 1, 0));

    Logs::CreateLog(std::string("Camera at position: ") + 
        std::to_string(m_cameraPosition.x) + ", " + 
        std::to_string(m_cameraPosition.y) + ", " + 
        std::to_string(m_cameraPosition.z) + " Facing:" + 
        std::to_string(m_cameraOrientation.x) + ", " +
        std::to_string(m_cameraOrientation.y) + ", " + 
        std::to_string(m_cameraOrientation.z),
        Data
    );
}

FirstPersonCamera::~FirstPersonCamera() {
    
}

glm::mat4 FirstPersonCamera::getModelViewMatrix() {
    glm::mat4 mvp = glm::mat4(1.0f);
    mvp = m_projectionMatrix * m_viewMatrix; // Remember, matrix multiplication is the other way around
    return mvp;
}

void FirstPersonCamera::updateCamera(float x, float y, float z) {
    m_cameraPosition = glm::vec3(m_cameraPosition.x + x, m_cameraPosition.y + y, m_cameraPosition.z + z);
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), m_cameraPosition);
    m_viewMatrix = glm::lookAt(m_cameraPosition, m_cameraPosition + m_cameraOrientation, glm::vec3(0, 1, 0));

    // m_cameraPosition = glm::vec3(m_cameraPosition.x + x, m_cameraPosition.y + y, m_cameraPosition.z + z);
    // glm::mat4 transform = glm::translate(glm::mat4(1.0f), m_cameraPosition);
    // m_viewMatrix = glm::inverse(transform);

    Logs::CreateLog(std::string("Camera at position: ") + 
        std::to_string(m_cameraPosition.x) + ", " + 
        std::to_string(m_cameraPosition.y) + ", " + 
        std::to_string(m_cameraPosition.z),
        Data
    );
}

void FirstPersonCamera::updateCamera(glm::vec3 coords) {
    m_cameraPosition = coords;
    m_viewMatrix = glm::lookAt(m_cameraPosition, m_cameraPosition + m_cameraOrientation, glm::vec3(0, 1, 0));

    /* 
        This is used to check if the item is in the frame of the camera. We need all X, Y, Z to be between -1 and 1 after division by W
        std::cout << "Rendering Cube at Position: " << glm::to_string(m_projectionMatrix * m_viewMatrix) << std::endl;
        glm::vec4 ItemPos = glm::vec4(0.0f, 0.0f, -3.0f, 1.0f);
        glm::vec4 clipPos = getModelViewMatrix() * ItemPos;
        glm::vec3 ndc = glm::vec3(clipPos) / clipPos.w;
        std::cout << "NDC Position of cube: " << glm::to_string(ndc) << std::endl;

        Logs::CreateLog(std::string("Camera at position: ") + 
            std::to_string(m_cameraPosition.x) + ", " + 
            std::to_string(m_cameraPosition.y) + ", " + 
            std::to_string(m_cameraPosition.z),
            Data
        );
    */
}

void FirstPersonCamera::checkCameraMovement(GLFWwindow *m_Window) {
    int width, height;
    glfwGetWindowSize(m_Window, &width, &height);

    if (m_firstMouse) {
        glfwSetCursorPos(m_Window, (width / 2), (height / 2));
        m_firstMouse = false;
    }

    double xpos, ypos;
    glfwGetCursorPos(m_Window, &xpos, &ypos);

    float rotX = sensitivity * (float)(ypos - (height / 2)) / height;
    float rotY = sensitivity * (float)(xpos - (width / 2)) / width;

    glm::vec3 newOrientation = glm::rotate(m_cameraOrientation, glm::radians(-rotX), glm::normalize(glm::cross(m_cameraOrientation, glm::vec3(0, 1, 0))));

    // Decides whether or not the next vertical Orientation is legal or not
    if (abs(glm::angle(newOrientation, glm::vec3(0, 1, 0)) - glm::radians(90.0f)) <= glm::radians(85.0f)) {
        m_cameraOrientation = newOrientation;
    }

    m_cameraOrientation = glm::rotate(m_cameraOrientation, glm::radians(-rotY), glm::vec3(0, 1, 0));

    // Sets mouse cursor to the middle of the screen so that it doesn't end up roaming around
    glfwSetCursorPos(m_Window, (width / 2), (height / 2));
}