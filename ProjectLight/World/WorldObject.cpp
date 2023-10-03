#include "WorldObject.h"
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"

WorldObject::WorldObject(Shader* shader, VertexArray* vertexArray): m_Shader(shader), m_VertexArray(vertexArray) {}

WorldObject::~WorldObject() {
    m_Shader = nullptr;
    m_VertexArray = nullptr;
}