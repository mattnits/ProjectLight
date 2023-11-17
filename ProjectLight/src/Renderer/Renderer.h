#pragma once
#include <glm/gtc/matrix_transform.hpp>

class VertexArray;
class Shader;
class WorldObject;

class Renderer {
    public:
        static void CreateRenderer(glm::mat4 ProjectionMatrix);
        static void DestroyRenderer();
        static void SetClearColour(const glm::vec4& color);
		static void Clear();

        static void UpdateCamera(int x, int y, int z, float rotation, glm::vec3 rotationAxis = glm::vec3(0, 0, 1)); 

        static void Render(Shader* shader, unsigned int vertexArray);
        static void RenderBuffer(Shader* shader, VertexArray* va);
        static void RenderWorldObject(WorldObject* worldObject);

        static glm::mat4 GetModelViewMatrix();

        static glm::mat4 ProjectionMatrix;
        static glm::mat4 ViewMatrix;
        static glm::mat4 ModelMatrix;
        static glm::vec3 CameraPosition;
        static float CameraRotation;
    private:
        static void Render3DWorldObject(WorldObject* worldObject);
        static void Render2DWorldObject(WorldObject* worldObject);
};