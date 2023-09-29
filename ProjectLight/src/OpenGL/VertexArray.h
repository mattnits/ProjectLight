#pragma once
#include <glm/glm.hpp>

class VertexArray {
	public:
		VertexArray();
		VertexArray(glm::vec4 positions[]);

		unsigned int getArray() { return m_VertexArray; }
		int getNumVerticies() { return m_numVertices; }

	private:
		unsigned int m_VertexArray, m_vertexBuffer, m_ElementBuffer;
		int m_numVertices;

};