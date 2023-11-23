#pragma once
#include <glm/glm.hpp>

class VertexArray {
	public:
		VertexArray(float vertices[], int size, bool hasElementBuffer = false);
		VertexArray(float vertices[], int posSize, unsigned int indicies[], int indSize);

		void SetElementBuffer(unsigned int indicies[], int size);
		void SetColorBuffer(float colors[], int size);

		unsigned int GetArrayBuffer() { return m_VertexArray; }
		unsigned int GetVertexBuffer() { return m_VertexBuffer; }
		unsigned int GetElementBuffer() { return m_ElementBuffer; }
		int GetNumVerticies() { return m_numVertices; }

	private:
		unsigned int m_VertexArray, m_VertexBuffer, m_ElementBuffer, m_ColorBuffer;
		int m_numVertices;

};