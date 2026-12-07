#ifndef LIGHTING_H
#define LIGHTING_H

#include <glm/glm.hpp>
#include <string>

enum class DisneyWorldId {
    Cinderella = 0,
    SnowWhite = 1,
    Aladdin = 2,
    Tangled = 3,
    LionKing = 4,
    LittleMermaid = 5,
    PeterPan = 6,
    Frozen = 7
};

struct WorldLighting {
    glm::vec3 dirLightDir;
    glm::vec3 dirLightColor;
    glm::vec3 ambientColor;
    glm::vec3 fogColor;
    float fogNear;
    float fogFar;
    glm::vec3 skyTopColor;
    glm::vec3 skyBottomColor;
    float shininess;
    float specularStrength;
    float rimStrength;

    static WorldLighting getPreset(DisneyWorldId id) {
        WorldLighting l;
        switch (id) {
            case DisneyWorldId::Cinderella:
                l.dirLightDir = glm::normalize(glm::vec3(-0.3f, -0.9f, -0.4f));
                l.dirLightColor = glm::vec3(1.0f, 0.96f, 0.88f);
                l.ambientColor = glm::vec3(0.35f, 0.38f, 0.48f);
                l.fogColor = glm::vec3(0.55f, 0.62f, 0.78f);
                l.fogNear = 28.0f;
                l.fogFar = 95.0f;
                l.skyTopColor = glm::vec3(0.12f, 0.22f, 0.45f);
                l.skyBottomColor = glm::vec3(0.68f, 0.75f, 0.88f);
                l.shininess = 32.0f;
                l.specularStrength = 0.65f;
                l.rimStrength = 0.55f;
                break;

            case DisneyWorldId::SnowWhite:
                l.dirLightDir = glm::normalize(glm::vec3(-0.5f, -0.8f, -0.3f));
                l.dirLightColor = glm::vec3(0.92f, 0.98f, 0.85f);
                l.ambientColor = glm::vec3(0.22f, 0.35f, 0.25f);
                l.fogColor = glm::vec3(0.30f, 0.42f, 0.32f);
                l.fogNear = 22.0f;
                l.fogFar = 85.0f;
                l.skyTopColor = glm::vec3(0.15f, 0.28f, 0.18f);
                l.skyBottomColor = glm::vec3(0.48f, 0.62f, 0.45f);
                l.shininess = 20.0f;
                l.specularStrength = 0.40f;
                l.rimStrength = 0.45f;
                break;

            case DisneyWorldId::Aladdin:
                l.dirLightDir = glm::normalize(glm::vec3(-0.2f, -0.7f, -0.6f));
                l.dirLightColor = glm::vec3(1.0f, 0.82f, 0.60f);
                l.ambientColor = glm::vec3(0.45f, 0.30f, 0.25f);
                l.fogColor = glm::vec3(0.85f, 0.65f, 0.48f);
                l.fogNear = 32.0f;
                l.fogFar = 110.0f;
                l.skyTopColor = glm::vec3(0.55f, 0.25f, 0.35f);
                l.skyBottomColor = glm::vec3(0.95f, 0.70f, 0.40f);
                l.shininess = 48.0f;
                l.specularStrength = 0.75f;
                l.rimStrength = 0.60f;
                break;

            case DisneyWorldId::Tangled:
                l.dirLightDir = glm::normalize(glm::vec3(-0.4f, -0.85f, -0.35f));
                l.dirLightColor = glm::vec3(1.0f, 0.92f, 0.72f);
                l.ambientColor = glm::vec3(0.38f, 0.28f, 0.42f);
                l.fogColor = glm::vec3(0.62f, 0.48f, 0.65f);
                l.fogNear = 25.0f;
                l.fogFar = 90.0f;
                l.skyTopColor = glm::vec3(0.25f, 0.15f, 0.42f);
                l.skyBottomColor = glm::vec3(0.82f, 0.62f, 0.45f);
                l.shininess = 36.0f;
                l.specularStrength = 0.60f;
                l.rimStrength = 0.70f;
                break;

            case DisneyWorldId::LionKing:
                l.dirLightDir = glm::normalize(glm::vec3(-0.2f, -0.9f, -0.4f));
                l.dirLightColor = glm::vec3(1.0f, 0.88f, 0.68f);
                l.ambientColor = glm::vec3(0.42f, 0.34f, 0.22f);
                l.fogColor = glm::vec3(0.82f, 0.68f, 0.42f);
                l.fogNear = 35.0f;
                l.fogFar = 115.0f;
                l.skyTopColor = glm::vec3(0.32f, 0.45f, 0.68f);
                l.skyBottomColor = glm::vec3(0.92f, 0.78f, 0.48f);
                l.shininess = 24.0f;
                l.specularStrength = 0.45f;
                l.rimStrength = 0.40f;
                break;

            case DisneyWorldId::LittleMermaid:
                l.dirLightDir = glm::normalize(glm::vec3(0.0f, -0.95f, -0.3f));
                l.dirLightColor = glm::vec3(0.65f, 0.95f, 1.0f);
                l.ambientColor = glm::vec3(0.18f, 0.38f, 0.55f);
                l.fogColor = glm::vec3(0.15f, 0.45f, 0.65f);
                l.fogNear = 20.0f;
                l.fogFar = 75.0f;
                l.skyTopColor = glm::vec3(0.08f, 0.25f, 0.45f);
                l.skyBottomColor = glm::vec3(0.20f, 0.60f, 0.80f);
                l.shininess = 64.0f;
                l.specularStrength = 0.85f;
                l.rimStrength = 0.80f;
                break;

            case DisneyWorldId::PeterPan:
                l.dirLightDir = glm::normalize(glm::vec3(-0.4f, -0.7f, -0.5f));
                l.dirLightColor = glm::vec3(0.75f, 0.88f, 1.0f);
                l.ambientColor = glm::vec3(0.20f, 0.25f, 0.42f);
                l.fogColor = glm::vec3(0.22f, 0.32f, 0.52f);
                l.fogNear = 28.0f;
                l.fogFar = 95.0f;
                l.skyTopColor = glm::vec3(0.05f, 0.08f, 0.22f);
                l.skyBottomColor = glm::vec3(0.28f, 0.38f, 0.60f);
                l.shininess = 32.0f;
                l.specularStrength = 0.55f;
                l.rimStrength = 0.65f;
                break;

            case DisneyWorldId::Frozen:
                l.dirLightDir = glm::normalize(glm::vec3(-0.3f, -0.85f, -0.45f));
                l.dirLightColor = glm::vec3(0.92f, 0.98f, 1.0f);
                l.ambientColor = glm::vec3(0.35f, 0.45f, 0.62f);
                l.fogColor = glm::vec3(0.70f, 0.82f, 0.95f);
                l.fogNear = 25.0f;
                l.fogFar = 100.0f;
                l.skyTopColor = glm::vec3(0.25f, 0.40f, 0.68f);
                l.skyBottomColor = glm::vec3(0.85f, 0.92f, 1.0f);
                l.shininess = 80.0f;
                l.specularStrength = 0.95f;
                l.rimStrength = 0.90f;
                break;
        }
        return l;
    }
};

#endif // LIGHTING_H
