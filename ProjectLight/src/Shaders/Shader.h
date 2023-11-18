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

	void UploadUniformMat4(const std::string& name, const glm::mat4& matrix);
	void UploadUniformVec3(const std::string& name, const glm::vec3& vec);
	void UploadFloat(const std::string& name, const float value);

private:
	uint32_t m_RendererID;

	unsigned int Compile(unsigned int type, const std::string& source);
	std::string ReadShaderFile(std::string filePath);
};