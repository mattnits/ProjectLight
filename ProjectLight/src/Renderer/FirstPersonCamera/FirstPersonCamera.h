#pragma once
#include <glm/gtc/matrix_transform.hpp>

class Shader;
class WorldObject;
class GLFWwindow;

enum RotationAxis {
    X_AXIS,
    Y_AXIS,
    Z_AXIS
};

const float MAX_CAMERA_ROTATION_RADIANS = 6.28319f; // 360 degrees in radians
const glm::vec3 UP_VECTOR = glm::vec3(0.0f, 1.0f, 0.0f);

class FirstPersonCamera {
    public:
        FirstPersonCamera();
        ~FirstPersonCamera();

        void updateCamera(float x, float y, float z);
        void updateCamera(glm::vec3 coords);
        void checkCameraMovement(GLFWwindow *m_Window);
        glm::mat4 getModelViewMatrix();
        glm::vec3 getCameraOrientation() { return m_cameraOrientation; }

    protected:
        glm::mat4 m_projectionMatrix;
        glm::mat4 m_viewMatrix;
        glm::mat4 m_modelMatrix;
        glm::vec3 m_cameraPosition;
        glm::vec3 m_cameraOrientation;
        float sensitivity = 8.0f;

        double m_lastX, m_lastY;
        bool m_firstMouse;
};