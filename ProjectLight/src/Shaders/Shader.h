#pragma once
#pragma once
#include <glm/glm.hpp>
#include <string>

class Shader {
public:
	Shader(std::string vertexSrc, std::string fragmentSrc);
	~Shader();
	
	void Bind() const;
	void Unbind() const;

	void UploadFloat(const std::string& name, const float value);
	void UploadUniformVec3(const std::string& name, const glm::vec3& vec);
	void UploadUniformVec4(const std::string& name, const glm::vec4& vec);
	void UploadUniformMat4(const std::string& name, const glm::mat4& matrix);
	void UploadUniformVec4Array(const std::string& name, const glm::vec4* values, int count);

	uint32_t getRendererID() const { return m_RendererID; }

private:
	uint32_t m_RendererID;

	unsigned int Compile(unsigned int type, const std::string& source);
	std::string ReadShaderFile(std::string filePath);
};