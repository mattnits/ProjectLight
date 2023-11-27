#pragma once
#include <glm/glm.hpp>

class VertexArray {
	public:
		VertexArray(float vertices[], int size, bool hasElementBuffer = false);

		// VertexArray(const VertexArray&) = delete;
		// VertexArray& operator=(const VertexArray &) = delete;
		
		// VertexArray(const VertexArray&& other);
		// VertexArray(VertexArray&& other);
		// VertexArray& operator=(VertexArray&& other) noexcept;

		void SetElementBuffer(unsigned int indicies[], int size);
		void SetColorBuffer(float colors[], int size);

		unsigned int GetArrayBuffer() { return m_VAO; }
		unsigned int GetVertexBuffer() { return m_VBO; }
		unsigned int GetElementBuffer() { return m_ElementBuffer; }

	private:
		unsigned int m_VAO, m_VBO, m_ElementBuffer, m_ColorBuffer;

};