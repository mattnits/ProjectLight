#pragma once
#include <glm/glm.hpp>

class VertexArray {
	public:
		VertexArray();
		VertexArray(glm::vec3 positions[], bool is3D = true);

		void GenVertexArray(glm::vec3 positions[]);
		void GenVertexArray(float positions[], int size);

		unsigned int GetArray() { return m_VertexArray; }
		int GetNumVerticies() { return m_numVertices; }
		bool Is3D() { return m_Is3D; }

	private:
		unsigned int m_VertexArray, m_vertexBuffer, m_ElementBuffer;
		int m_numVertices;
		bool m_Is3D;

};