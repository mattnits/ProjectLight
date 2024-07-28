#include <glad/glad.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <iostream>

#include "ThirdPersonCamera.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"
#include "../../Logs/Logs.h"
#include "../../../World/WorldObject.h"

glm::mat4 ThirdPersonCamera::ProjectionMatrix = glm::mat4(1.0f);
glm::mat4 ThirdPersonCamera::ViewMatrix = glm::mat4(1.0f);
glm::mat4 ThirdPersonCamera::ModelMatrix = glm::mat4(1.0f);
glm::vec3 ThirdPersonCamera::CameraPosition = glm::vec3(0.0f);
// float ThirdPersonCamera::CameraRotation = 5.556810f;
float ThirdPersonCamera::CameraRotation = 5.316399f;
int ThirdPersonCamera::m_CameraAcceleration = 0;

void ThirdPersonCamera::CreateRenderer(glm::mat4 ProjectionMatrix) {
    ThirdPersonCamera::ProjectionMatrix = ProjectionMatrix;
    // ThirdPersonCamera::CameraPosition = glm::vec3(0.0f, 8.0f, 6.0f);
    // ThirdPersonCamera::CameraPosition = glm::vec3(1.2f, 1.0f, 1.2f);

    glm::mat4 transform = glm::translate(glm::mat4(1.0f), ThirdPersonCamera::CameraPosition) * glm::rotate(glm::mat4(1.0f), ThirdPersonCamera::CameraRotation, glm::vec3(1, 0, 0));
    ThirdPersonCamera::ViewMatrix = glm::inverse(transform);
}

void ThirdPersonCamera::DestroyRenderer() {

}

void ThirdPersonCamera::SetCameraPosition(float x, float y, float z) {
    ThirdPersonCamera::CameraPosition = glm::vec3(x, y, z);
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), ThirdPersonCamera::CameraPosition) * glm::rotate(glm::mat4(1.0f), ThirdPersonCamera::CameraRotation, glm::vec3(1, 0, 0));
    ThirdPersonCamera::ViewMatrix = glm::inverse(transform);
}

glm::mat4 ThirdPersonCamera::GetModelViewMatrix() {
    glm::mat4 mvp = glm::mat4(1.0f);
    mvp = ThirdPersonCamera::ProjectionMatrix * ThirdPersonCamera::ViewMatrix * ThirdPersonCamera::ModelMatrix; // Remember, matrix multiplication is the other way around
    return mvp;
}

void ThirdPersonCamera::UpdateCamera(float x, float y, float z, float rotation, glm::vec3 rotationAxis) {
    ThirdPersonCamera::CameraPosition = glm::vec3(ThirdPersonCamera::CameraPosition.x + x, ThirdPersonCamera::CameraPosition.y + y, ThirdPersonCamera::CameraPosition.z + z);
    ThirdPersonCamera::UpdateCameraRotation(rotation);
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), ThirdPersonCamera::CameraPosition) * glm::rotate(glm::mat4(1.0f), ThirdPersonCamera::CameraRotation, rotationAxis);
    ThirdPersonCamera::ViewMatrix = glm::inverse(transform);
    Logs::CreateLog(std::string("Camera at position: ") + 
        std::to_string(ThirdPersonCamera::CameraPosition.x) + ", " + 
        std::to_string(ThirdPersonCamera::CameraPosition.y) + ", " + 
        std::to_string(ThirdPersonCamera::CameraPosition.z) + " Rotation: " +
        std::to_string(CameraRotation) + " radians = " +
        std::to_string(RadiansToDegrees(CameraRotation)) + " degrees ",
        Data
    );
}

void ThirdPersonCamera::UpdateCameraRotation(float rotation) {
    float radians = DegreesToRadians(rotation) + ThirdPersonCamera::CameraRotation;
    if (radians < 0) {
        radians = 6.28319 + radians;
    } else if (radians > 6.283) {
        radians = 6.283 - radians;
    }
    ThirdPersonCamera::CameraRotation = radians;
}

float ThirdPersonCamera::DegreesToRadians(float degrees) {    
    return degrees *  glm::pi<float>() / 180;
}

float ThirdPersonCamera::RadiansToDegrees(float radians) {
    return radians * 180 / glm::pi<float>();
}