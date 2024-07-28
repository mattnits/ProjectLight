#pragma once
#include <glm/gtc/matrix_transform.hpp>

class Shader;
class WorldObject;

class ThirdPersonCamera {
    public:
        static void CreateRenderer(glm::mat4 ProjectionMatrix);
        static void DestroyRenderer();
        static void SetClearColour(const glm::vec4& color);
		static void Clear();

        static void UpdateCamera(float x, float y, float z, float rotation, glm::vec3 rotationAxis = glm::vec3(1, 0, 0));
        static void SetCameraPosition(float x, float y, float z);

        static glm::mat4 GetModelViewMatrix();
        static float DegreesToRadians(float degrees);
        static float RadiansToDegrees(float radians);

    protected:
        static glm::mat4 ProjectionMatrix;
        static glm::mat4 ViewMatrix;
        static glm::mat4 ModelMatrix;
        static glm::vec3 CameraPosition;
        static float CameraRotation;
        static int m_CameraAcceleration;

        static void UpdateCameraRotation(float radians);

};