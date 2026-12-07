#include "Texture.h"
#include <stb_image.h>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>

Texture::Texture() : m_textureID(0), m_width(0), m_height(0), m_channels(0) {}

Texture::~Texture() {
    if (m_textureID != 0) {
        glDeleteTextures(1, &m_textureID);
    }
}

bool Texture::loadFromFile(const std::string& path) {
    if (m_textureID != 0) {
        glDeleteTextures(1, &m_textureID);
        m_textureID = 0;
    }

    stbi_set_flip_vertically_on_load(1);
    unsigned char* data = stbi_load(path.c_str(), &m_width, &m_height, &m_channels, 4);
    if (!data) {
        std::cerr << "[WARN] Failed to load texture from: " << path << ", generating fallback." << std::endl;
        generateProcedural(ProceduralTextureType::Cobblestone);
        return false;
    }

    glGenTextures(1, &m_textureID);
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
    return true;
}

void Texture::generateProcedural(ProceduralTextureType type, int width, int height) {
    if (m_textureID != 0) {
        glDeleteTextures(1, &m_textureID);
    }

    m_width = width;
    m_height = height;
    m_channels = 4;

    std::vector<unsigned char> data(width * height * 4);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int idx = (y * width + x) * 4;
            unsigned char r = 255, g = 255, b = 255, a = 255;

            switch (type) {
                case ProceduralTextureType::Cobblestone: {
                    int cellX = x / 16;
                    int cellY = y / 8;
                    int edge = (x % 16 == 0 || y % 8 == 0) ? 50 : 200;
                    int variation = ((cellX * 37 + cellY * 73) % 40) - 20;
                    r = std::clamp(edge + variation, 0, 255);
                    g = std::clamp(edge + variation - 10, 0, 255);
                    b = std::clamp(edge + variation - 5, 0, 255);
                    break;
                }
                case ProceduralTextureType::SandDunes: {
                    float wave = std::sin(x * 0.15f + y * 0.05f) * 0.5f + 0.5f;
                    r = (unsigned char)(230 + wave * 25);
                    g = (unsigned char)(190 + wave * 30);
                    b = (unsigned char)(110 + wave * 20);
                    break;
                }
                case ProceduralTextureType::EnchantedWood: {
                    float grain = std::sin(y * 0.4f + std::sin(x * 0.1f) * 3.0f) * 0.5f + 0.5f;
                    r = (unsigned char)(90 + grain * 40);
                    g = (unsigned char)(55 + grain * 25);
                    b = (unsigned char)(25 + grain * 15);
                    break;
                }
                case ProceduralTextureType::CoronaLanternGlow: {
                    float dx = (float)(x - width / 2) / (width / 2);
                    float dy = (float)(y - height / 2) / (height / 2);
                    float dist = std::sqrt(dx * dx + dy * dy);
                    float glow = std::clamp(1.0f - dist, 0.0f, 1.0f);
                    r = (unsigned char)(255);
                    g = (unsigned char)(210 * glow + 40);
                    b = (unsigned char)(100 * glow + 20);
                    break;
                }
                case ProceduralTextureType::SavannahEarth: {
                    int noise = ((x * 17 + y * 31) % 50);
                    r = (unsigned char)(180 + noise);
                    g = (unsigned char)(130 + noise / 2);
                    b = (unsigned char)(60 + noise / 3);
                    break;
                }
                case ProceduralTextureType::OceanRipples: {
                    float rip = std::sin(x * 0.2f) * std::cos(y * 0.2f) * 0.5f + 0.5f;
                    r = (unsigned char)(20 + rip * 40);
                    g = (unsigned char)(120 + rip * 80);
                    b = (unsigned char)(200 + rip * 55);
                    break;
                }
                case ProceduralTextureType::PiratePlanks: {
                    int plank = (y / 12) % 2;
                    int line = (y % 12 == 0) ? 30 : 130;
                    r = (unsigned char)(line + plank * 20);
                    g = (unsigned char)(line * 0.7f + plank * 15);
                    b = (unsigned char)(line * 0.4f + plank * 10);
                    break;
                }
                case ProceduralTextureType::IceCrystals: {
                    float cr = std::sin(x * 0.3f + y * 0.3f) * std::cos(x * 0.3f - y * 0.3f);
                    cr = std::abs(cr);
                    r = (unsigned char)(190 + cr * 65);
                    g = (unsigned char)(220 + cr * 35);
                    b = (unsigned char)(255);
                    break;
                }
            }

            data[idx + 0] = r;
            data[idx + 1] = g;
            data[idx + 2] = b;
            data[idx + 3] = a;
        }
    }

    glGenTextures(1, &m_textureID);
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data.data());
    glGenerateMipmap(GL_TEXTURE_2D);
}

void Texture::bind(unsigned int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, m_textureID);
}

void Texture::unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}
