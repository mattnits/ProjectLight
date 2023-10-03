#include "WorldObject.h"
#include "../src/OpenGL/VertexArray.h"
#include "../src/Shaders/Shader.h"

WorldObject::WorldObject(Shader* shader, VertexArray* vertexArray): m_Shader(shader), m_VertexArray(vertexArray) {}

WorldObject::~WorldObject() {
    delete m_Shader;
    delete m_VertexArray;
}