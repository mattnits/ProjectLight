#include "Shader.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include "utils.h"

Shader::Shader(std::string vertexSrc, std::string fragmentSrc) {
    std::string vertexShaderCode = ReadShaderFile(vertexSrc);
    std::string fragmentShaderCode = ReadShaderFile(fragmentSrc);
    if (vertexShaderCode.size() == 0 || fragmentShaderCode.size() == 0) {
        return;
    }

    unsigned int vs = Compile(GL_VERTEX_SHADER, vertexShaderCode);
    unsigned int fs = Compile(GL_FRAGMENT_SHADER, fragmentShaderCode);
    if (vs == -1 || fs == -1) return;
    m_RendererID = glCreateProgram();

    glAttachShader(m_RendererID, vs);
    glAttachShader(m_RendererID, fs);
    glLinkProgram(m_RendererID);

    int result;
    glGetProgramiv(m_RendererID, GL_COMPILE_STATUS, &result);
    if (result == GL_FALSE) {
        int len;
        glGetProgramiv(m_RendererID, GL_INFO_LOG_LENGTH, &len);
        char* message = (char*)alloca(len * sizeof(char));
        glGetShaderInfoLog(m_RendererID, len, &len, message);
        std::cout << "Failed to link shaders" << std::endl;
        std::cout << message << std::endl;
        glDeleteProgram(m_RendererID);
        glDeleteShader(vs);
        glDeleteShader(fs);
        return;
    }

    glValidateProgram(m_RendererID);

    glDeleteShader(vs);
    glDeleteShader(fs);
}


Shader::~Shader() {
    glDeleteProgram(m_RendererID);
}

unsigned int Shader::Compile(unsigned int type, const std::string& source) {
    unsigned int id = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);

    // Need to do Error Handling
    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
    if (result == GL_FALSE) {
        int len;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &len);
        char* message = (char*)alloca(len * sizeof(char));
        glGetShaderInfoLog(id, len, &len, message);
        std::cout << "Failed to compile " << (type == GL_VERTEX_SHADER ? "vertex" : "fragment") << " shader" << std::endl;
        std::cout << message << std::endl;
        glDeleteShader(id);
        return -1;
    }

    return id;
}

void Shader::Bind() const {
    glUseProgram(m_RendererID);
}

void Shader::Unbind() const {
    glUseProgram(0);
}

// SHADER MUST BE BOUND FIRST
void Shader::UploadFloat(const std::string& name, const float value) {
    GLint location = glGetUniformLocation(m_RendererID, name.c_str());
    glUniform1f(location, value);
}

void Shader::UploadUniformVec3(const std::string& name, const glm::vec3& vec) {
    GLint location = glGetUniformLocation(m_RendererID, name.c_str());
    glUniform3fv(location, 1, glm::value_ptr(vec));
}

void Shader::UploadUniformVec4(const std::string& name, const glm::vec4& vec) {
    GLint location = glGetUniformLocation(m_RendererID, name.c_str());
    glUniform4fv(location, 1, glm::value_ptr(vec));
}

void Shader::UploadUniformVec4Array(const std::string& name, const glm::vec4* values, int count) {
    GLint location = glGetUniformLocation(m_RendererID, name.c_str());
    glUniform4fv(location, count, &values[0][0]);
}

void Shader::UploadUniformMat4(const std::string& name, const glm::mat4& matrix) {
    GLint location = glGetUniformLocation(m_RendererID, name.c_str());
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

// https://learnopengl.com/Getting-started/Shaders
// Used to read shader files and convert them to strings
std::string Shader::ReadShaderFile(std::string filePath) {
    std::string shaderCode;
    std::ifstream shaderFile;
    // TODO: Can't use exact file path here //
    //fs::current_path().generic_string()
    const std::string pathToShaders = PROJECT_PATH + "/src/Shaders/" + filePath;
    // ensure ifstream objects can throw exceptions:
    shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try
    {
        // open files
        shaderFile.open(pathToShaders);
        std::stringstream shaderStream;
        // read file's buffer contents into streams
        shaderStream << shaderFile.rdbuf();
        // close file handlers
        shaderFile.close();
        // convert stream into string
        shaderCode = shaderStream.str();
    }
    catch (std::ifstream::failure e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ::FILEPATH = " << pathToShaders << std::endl;
        return "";
    }
    return shaderCode;
}