#pragma once
#include <glm/glm.hpp>

class VertexArray {
	public:
		VertexArray(float positions[], int size);
		VertexArray(float positions[], int posSize, unsigned int indicies[], int indSize);

		void SetElementBuffer(unsigned int indicies[], int size);

		unsigned int GetArray() { return m_VertexArray; }
		unsigned int GetElementBuffer() { return m_ElementBuffer; }
		int GetNumVerticies() { return m_numVertices; }

	private:
		unsigned int m_VertexArray, m_VertexBuffer, m_ElementBuffer;
		int m_numVertices;

};