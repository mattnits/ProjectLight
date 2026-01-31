#pragma once
#include <iostream>

class Texture {
    public:
        Texture(std::string texturePath);

        unsigned int getTexture() { return texture; }
        void bind(bool culling = true);
        void unbind();

        int getHeight() const { return m_Height; }
        int getWidth() const { return m_Width; }
    private:
        unsigned int texture;
        int m_Height, m_Width;
};