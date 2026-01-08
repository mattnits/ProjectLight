#pragma once
#include <glm/gtc/matrix_transform.hpp>

class Shader;
class WorldObject;

class FirstPersonCamera {
    public:
        FirstPersonCamera();
        ~FirstPersonCamera();
        void DestroyRenderer();
        void SetClearColour(const glm::vec4& color);
		void Clear();
        
        // void SetCameraPosition(float x, float y, float z);

        glm::mat4 GetModelViewMatrix();
        float DegreesToRadians(float degrees);
        float RadiansToDegrees(float radians);

    protected:
        glm::mat4 ProjectionMatrix;
        glm::mat4 ViewMatrix;
        glm::mat4 ModelMatrix;
        glm::vec3 CameraPosition;
        float CameraRotation;
        int m_CameraAcceleration;

        void UpdateCameraRotation(float radians);
        void UpdateCamera(float x, float y, float z, float rotation, glm::vec3 rotationAxis = glm::vec3(1, 0, 0));

};