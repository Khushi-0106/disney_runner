#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include <string>

enum class ProceduralTextureType {
    Cobblestone,
    SandDunes,
    EnchantedWood,
    CoronaLanternGlow,
    SavannahEarth,
    OceanRipples,
    PiratePlanks,
    IceCrystals
};

class Texture {
public:
    Texture();
    ~Texture();

    bool loadFromFile(const std::string& path);
    void generateProcedural(ProceduralTextureType type, int width = 128, int height = 128);

    void bind(unsigned int unit = 0) const;
    void unbind() const;

    GLuint getID() const { return m_textureID; }
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }

private:
    GLuint m_textureID;
    int m_width;
    int m_height;
    int m_channels;
};

#endif // TEXTURE_H
