#pragma once
#include <glm/glm.hpp>

class VertexArray {
	public:
		VertexArray();
		VertexArray(glm::vec4 positions[]);

		unsigned int getArray() { return m_VertexArray; }

	private:
		unsigned int m_VertexArray, m_vertexBuffer, m_ElementBuffer;

};