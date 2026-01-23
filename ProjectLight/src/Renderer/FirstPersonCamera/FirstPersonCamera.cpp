#include <glad/glad.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <iostream>

#include "src/Logs/Logs.h"

#include "FirstPersonCamera.h"
#include "../../OpenGL/VertexArray.h"
#include "../../Shaders/Shader.h"
#include "../../../World/WorldObject.h"

// glm::mat4 ThirdPersonCamera::ProjectionMatrix = glm::mat4(1.0f);
// glm::mat4 ThirdPersonCamera::ViewMatrix = glm::mat4(1.0f);
// glm::mat4 ThirdPersonCamera::ModelMatrix = glm::mat4(1.0f);
// glm::vec3 ThirdPersonCamera::CameraPosition = glm::vec3(0.0f);
// // float ThirdPersonCamera::CameraRotation = 5.556810f;
// float ThirdPersonCamera::CameraRotation = 5.316399f;
// int ThirdPersonCamera::m_CameraAcceleration = 0;

// void ThirdPersonCamera::CreateRenderer(glm::mat4 ProjectionMatrix) {
//     ThirdPersonCamera::ProjectionMatrix = ProjectionMatrix;
//     // ThirdPersonCamera::CameraPosition = glm::vec3(0.0f, 8.0f, 6.0f);
//     // ThirdPersonCamera::CameraPosition = glm::vec3(1.2f, 1.0f, 1.2f);

//     glm::mat4 transform = glm::translate(glm::mat4(1.0f), ThirdPersonCamera::CameraPosition) * glm::rotate(glm::mat4(1.0f), ThirdPersonCamera::CameraRotation, glm::vec3(1, 0, 0));
//     ThirdPersonCamera::ViewMatrix = glm::inverse(transform);
// }

FirstPersonCamera::FirstPersonCamera() {
    FirstPersonCamera::ProjectionMatrix = glm::perspective(glm::radians(45.0f), (float)16/9, 0.1f, 100.0f); // TODO: Config

    glm::mat4 transform = glm::translate(glm::mat4(1.0f), FirstPersonCamera::CameraPosition) * glm::rotate(glm::mat4(1.0f), FirstPersonCamera::CameraRotation, glm::vec3(1, 0, 0));
    FirstPersonCamera::ViewMatrix = glm::inverse(transform);
}

FirstPersonCamera::~FirstPersonCamera() {

}