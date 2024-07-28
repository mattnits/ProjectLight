#pragma once
#include <glm/gtc/matrix_transform.hpp>

class VertexArray;
class Shader;
class WorldObject;

class DefaultRenderer {
    public:
        static void SetClearColour(const glm::vec4& color);
		static void Clear();
        static bool GetWireframeValue() { return WireframeActive; }
        static void SetWireframeValue(bool value) { WireframeActive = value; }

    protected:
        static bool WireframeActive;

        static void UpdateCameraRotation(float radians);

};