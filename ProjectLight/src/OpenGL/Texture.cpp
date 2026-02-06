#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <glad/glad.h>
#include <filesystem>
#include "Texture.h"
#include "utils.h"

namespace fs = std::filesystem;

Texture::Texture(std::string texturePath) : m_Height(0), m_Width(0) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    // load and generate the texture
    int nrChannels;
    stbi_set_flip_vertically_on_load(true);
    // std::string path = fs::current_path().generic_string() + "/Textures/" + texturePath.c_str();
    std::string path = PROJECT_PATH + "/Textures/" + texturePath;
    std::cout << "Loading texture from: " << path << std::endl;
    unsigned char* data = stbi_load(path.c_str(), &m_Width, &m_Height, &nrChannels, 0);
    if (data) {
        GLenum format = GL_RGB;
        if (nrChannels == 4) {
            format = GL_RGBA;
        } else if (nrChannels == 3) {
            format = GL_RGB;
        } else if (nrChannels == 1) {
            format = GL_RED;
        } else {
            std::cout << "Unsupported number of channels: " << nrChannels << std::endl;
            stbi_image_free(data);
            return;
        }
        glTexImage2D(GL_TEXTURE_2D, 0, format == GL_RGBA ? GL_RGBA8 : GL_RGB8, m_Width, m_Height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture" << std::endl;
    }
    std::cout << "Texture loaded with width: " << m_Width << " height: " << m_Height << " channels: " << nrChannels << std::endl;
    stbi_image_free(data);
}

void Texture::bind(bool culling) { 
    glBindTexture(GL_TEXTURE_2D, texture); 
    if (culling) {
        // glEnable(GL_CULL_FACE);
        // glCullFace(GL_BACK);
        // glFrontFace(GL_CCW); // assumes counter-clockwise winding is front
    }
}
void Texture::unbind() { 
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_CULL_FACE);
}