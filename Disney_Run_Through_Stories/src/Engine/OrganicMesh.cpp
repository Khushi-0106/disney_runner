#include "OrganicMesh.h"
#include <cmath>
#include <algorithm>

namespace OrganicMesh {

const float PI = 3.14159265358979323846f;

void addSphere(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
               const glm::vec3& center, float radius, int rings, int sectors, const glm::vec4& color) {
    unsigned int baseIndex = static_cast<unsigned int>(verts.size());

    for (int r = 0; r <= rings; ++r) {
        float phi = PI * (float)r / (float)rings;
        float y = std::cos(phi) * radius;
        float ringRadius = std::sin(phi) * radius;

        for (int s = 0; s <= sectors; ++s) {
            float theta = 2.0f * PI * (float)s / (float)sectors;
            float x = std::cos(theta) * ringRadius;
            float z = std::sin(theta) * ringRadius;

            glm::vec3 normal = glm::normalize(glm::vec3(x, y, z));
            glm::vec2 uv((float)s / (float)sectors, (float)r / (float)rings);

            verts.emplace_back(center + glm::vec3(x, y, z), normal, uv, color);
        }
    }

    for (int r = 0; r < rings; ++r) {
        for (int s = 0; s < sectors; ++s) {
            unsigned int cur = baseIndex + r * (sectors + 1) + s;
            unsigned int next = cur + (sectors + 1);

            inds.push_back(cur);
            inds.push_back(next);
            inds.push_back(cur + 1);

            inds.push_back(cur + 1);
            inds.push_back(next);
            inds.push_back(next + 1);
        }
    }
}

void addEllipsoid(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                  const glm::vec3& center, const glm::vec3& radii, int rings, int sectors, const glm::vec4& color) {
    unsigned int baseIndex = static_cast<unsigned int>(verts.size());

    for (int r = 0; r <= rings; ++r) {
        float phi = PI * (float)r / (float)rings;
        float y = std::cos(phi) * radii.y;
        float sinPhi = std::sin(phi);

        for (int s = 0; s <= sectors; ++s) {
            float theta = 2.0f * PI * (float)s / (float)sectors;
            float x = std::cos(theta) * sinPhi * radii.x;
            float z = std::sin(theta) * sinPhi * radii.z;

            glm::vec3 norm = glm::normalize(glm::vec3(x / (radii.x * radii.x), y / (radii.y * radii.y), z / (radii.z * radii.z)));
            glm::vec2 uv((float)s / (float)sectors, (float)r / (float)rings);

            verts.emplace_back(center + glm::vec3(x, y, z), norm, uv, color);
        }
    }

    for (int r = 0; r < rings; ++r) {
        for (int s = 0; s < sectors; ++s) {
            unsigned int cur = baseIndex + r * (sectors + 1) + s;
            unsigned int next = cur + (sectors + 1);

            inds.push_back(cur);
            inds.push_back(next);
            inds.push_back(cur + 1);

            inds.push_back(cur + 1);
            inds.push_back(next);
            inds.push_back(next + 1);
        }
    }
}

void addTaperedCylinder(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                        const glm::vec3& base, const glm::vec3& top, float rBase, float rTop, int sectors, const glm::vec4& color) {
    unsigned int baseIndex = static_cast<unsigned int>(verts.size());
    glm::vec3 dir = top - base;
    float len = glm::length(dir);
    if (len < 1e-5f) return;
    glm::vec3 dNorm = dir / len;

    glm::vec3 arbitrary = (std::abs(dNorm.y) > 0.9f) ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 side = glm::normalize(glm::cross(dNorm, arbitrary));
    glm::vec3 up = glm::normalize(glm::cross(dNorm, side));

    for (int s = 0; s <= sectors; ++s) {
        float theta = 2.0f * PI * (float)s / (float)sectors;
        float cosT = std::cos(theta);
        float sinT = std::sin(theta);
        glm::vec3 radDir = side * cosT + up * sinT;

        // Base vertex
        glm::vec3 pBase = base + radDir * rBase;
        verts.emplace_back(pBase, radDir, glm::vec2((float)s / sectors, 0.0f), color);

        // Top vertex
        glm::vec3 pTop = top + radDir * rTop;
        verts.emplace_back(pTop, radDir, glm::vec2((float)s / sectors, 1.0f), color);
    }

    for (int s = 0; s < sectors; ++s) {
        unsigned int b1 = baseIndex + s * 2;
        unsigned int t1 = b1 + 1;
        unsigned int b2 = baseIndex + (s + 1) * 2;
        unsigned int t2 = b2 + 1;

        inds.push_back(b1);
        inds.push_back(t1);
        inds.push_back(b2);

        inds.push_back(b2);
        inds.push_back(t1);
        inds.push_back(t2);
    }
}

void addDisneyFace(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                   const glm::vec3& headCenter, float headRadius, const glm::vec4& skinColor,
                   const glm::vec4& eyeColor, const glm::vec4& lipColor) {
    // 1. Cute Smooth Stylized Chibi Head (slightly rounded Disney proportions)
    addEllipsoid(verts, inds, headCenter, glm::vec3(headRadius * 0.96f, headRadius * 1.02f, headRadius * 0.98f), 12, 16, skinColor);

    // 2. Large, Wide, Expressive Sparkling Disney Eyes (Left & Right)
    float eyeOffsetZ = -headRadius * 0.84f;
    float eyeOffsetY = headRadius * 0.10f;
    float eyeOffsetX = headRadius * 0.34f;

    // Eyeballs (pure white sclera with soft luster)
    glm::vec4 scleraColor(0.99f, 0.99f, 1.0f, 1.0f);
    addEllipsoid(verts, inds, headCenter + glm::vec3(-eyeOffsetX, eyeOffsetY, eyeOffsetZ),
                 glm::vec3(headRadius * 0.25f, headRadius * 0.23f, headRadius * 0.12f), 8, 10, scleraColor);
    addEllipsoid(verts, inds, headCenter + glm::vec3(eyeOffsetX, eyeOffsetY, eyeOffsetZ),
                 glm::vec3(headRadius * 0.25f, headRadius * 0.23f, headRadius * 0.12f), 8, 10, scleraColor);

    // Irises (Vibrant jewel Disney eye color)
    addEllipsoid(verts, inds, headCenter + glm::vec3(-eyeOffsetX, eyeOffsetY, eyeOffsetZ - headRadius * 0.08f),
                 glm::vec3(headRadius * 0.16f, headRadius * 0.16f, headRadius * 0.06f), 6, 8, eyeColor);
    addEllipsoid(verts, inds, headCenter + glm::vec3(eyeOffsetX, eyeOffsetY, eyeOffsetZ - headRadius * 0.08f),
                 glm::vec3(headRadius * 0.16f, headRadius * 0.16f, headRadius * 0.06f), 6, 8, eyeColor);

    // Pupils (Deep black)
    glm::vec4 pupilColor(0.04f, 0.04f, 0.05f, 1.0f);
    addEllipsoid(verts, inds, headCenter + glm::vec3(-eyeOffsetX, eyeOffsetY, eyeOffsetZ - headRadius * 0.11f),
                 glm::vec3(headRadius * 0.08f, headRadius * 0.08f, headRadius * 0.04f), 5, 6, pupilColor);
    addEllipsoid(verts, inds, headCenter + glm::vec3(eyeOffsetX, eyeOffsetY, eyeOffsetZ - headRadius * 0.11f),
                 glm::vec3(headRadius * 0.08f, headRadius * 0.08f, headRadius * 0.04f), 5, 6, pupilColor);

    // Sparkling Eye Glint Highlights (Glossy Disney reflections!)
    glm::vec4 glintColor(1.0f, 1.0f, 1.0f, 1.0f);
    addSphere(verts, inds, headCenter + glm::vec3(-eyeOffsetX + headRadius * 0.05f, eyeOffsetY + headRadius * 0.05f, eyeOffsetZ - headRadius * 0.13f),
              headRadius * 0.042f, 4, 6, glintColor);
    addSphere(verts, inds, headCenter + glm::vec3(eyeOffsetX + headRadius * 0.05f, eyeOffsetY + headRadius * 0.05f, eyeOffsetZ - headRadius * 0.13f),
              headRadius * 0.042f, 4, 6, glintColor);
    // Secondary micro-sparkle glint
    addSphere(verts, inds, headCenter + glm::vec3(-eyeOffsetX - headRadius * 0.04f, eyeOffsetY - headRadius * 0.04f, eyeOffsetZ - headRadius * 0.13f),
              headRadius * 0.022f, 3, 5, glintColor);
    addSphere(verts, inds, headCenter + glm::vec3(eyeOffsetX - headRadius * 0.04f, eyeOffsetY - headRadius * 0.04f, eyeOffsetZ - headRadius * 0.13f),
              headRadius * 0.022f, 3, 5, glintColor);

    // 3. Cute Arched Eyebrows
    glm::vec4 browColor(eyeColor.r * 0.5f, eyeColor.g * 0.5f, eyeColor.b * 0.5f, 1.0f);
    addEllipsoid(verts, inds, headCenter + glm::vec3(-eyeOffsetX, eyeOffsetY + headRadius * 0.22f, eyeOffsetZ * 0.94f),
                 glm::vec3(headRadius * 0.20f, headRadius * 0.04f, headRadius * 0.05f), 5, 6, browColor);
    addEllipsoid(verts, inds, headCenter + glm::vec3(eyeOffsetX, eyeOffsetY + headRadius * 0.22f, eyeOffsetZ * 0.94f),
                 glm::vec3(headRadius * 0.20f, headRadius * 0.04f, headRadius * 0.05f), 5, 6, browColor);

    // 4. Adorable Rosy Blushing Cheeks (Peachy-pink blush)
    glm::vec4 blushColor(1.0f, 0.54f, 0.65f, 0.65f);
    addEllipsoid(verts, inds, headCenter + glm::vec3(-eyeOffsetX * 1.12f, -headRadius * 0.14f, eyeOffsetZ * 0.92f),
                 glm::vec3(headRadius * 0.16f, headRadius * 0.10f, headRadius * 0.08f), 6, 8, blushColor);
    addEllipsoid(verts, inds, headCenter + glm::vec3(eyeOffsetX * 1.12f, -headRadius * 0.14f, eyeOffsetZ * 0.92f),
                 glm::vec3(headRadius * 0.16f, headRadius * 0.10f, headRadius * 0.08f), 6, 8, blushColor);

    // 5. Delicate Cute Button Nose
    addSphere(verts, inds, headCenter + glm::vec3(0.0f, -headRadius * 0.06f, eyeOffsetZ * 1.06f),
              headRadius * 0.075f, 6, 8, skinColor * 0.96f);

    // 6. Cheerful Sweet Upward Curved Smile
    addEllipsoid(verts, inds, headCenter + glm::vec3(0.0f, -headRadius * 0.30f, eyeOffsetZ * 0.94f),
                 glm::vec3(headRadius * 0.26f, headRadius * 0.08f, headRadius * 0.08f), 6, 8, lipColor);
}

void addHairBun(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                const glm::vec3& headCenter, float headRadius, const glm::vec4& hairColor) {
    // Hair volume cap
    addEllipsoid(verts, inds, headCenter + glm::vec3(0.0f, headRadius * 0.25f, headRadius * 0.15f),
                 glm::vec3(headRadius * 1.05f, headRadius * 0.95f, headRadius * 1.05f), 10, 14, hairColor);

    // High royal bun / topknot
    addSphere(verts, inds, headCenter + glm::vec3(0.0f, headRadius * 1.15f, -headRadius * 0.1f),
              headRadius * 0.48f, 10, 12, hairColor);
}

void addLongHairBraids(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                       const glm::vec3& headCenter, float headRadius, const glm::vec4& hairColor) {
    // Main hair canopy
    addEllipsoid(verts, inds, headCenter + glm::vec3(0.0f, headRadius * 0.2f, headRadius * 0.2f),
                 glm::vec3(headRadius * 1.08f, headRadius * 1.0f, headRadius * 1.12f), 10, 14, hairColor);

    // Flowing braided ponytail dropping down back
    for (int i = 0; i < 5; ++i) {
        float t = (float)i / 4.0f;
        glm::vec3 bPos = headCenter + glm::vec3(0.0f, -headRadius * (0.8f + t * 1.6f), headRadius * (0.8f + std::sin(t * 3.0f) * 0.2f));
        addSphere(verts, inds, bPos, headRadius * (0.35f - t * 0.08f), 8, 10, hairColor);
    }
}

void addFlowingDress(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                     const glm::vec3& waistPos, float waistR, float bottomR, float height,
                     int rings, int sectors, const glm::vec4& dressColor) {
    unsigned int baseIndex = static_cast<unsigned int>(verts.size());

    for (int r = 0; r <= rings; ++r) {
        float v = (float)r / (float)rings;
        float y = waistPos.y - v * height;
        float currentR = glm::mix(waistR, bottomR, std::pow(v, 1.4f));

        for (int s = 0; s <= sectors; ++s) {
            float u = (float)s / (float)sectors;
            float theta = 2.0f * PI * u;
            // Add delicate flowing pleat waves
            float wave = 1.0f + 0.08f * std::sin(u * 12.0f * PI);
            float x = waistPos.x + std::cos(theta) * currentR * wave;
            float z = waistPos.z + std::sin(theta) * currentR * wave;

            glm::vec3 norm = glm::normalize(glm::vec3(std::cos(theta), 0.3f, std::sin(theta)));
            verts.emplace_back(glm::vec3(x, y, z), norm, glm::vec2(u, v), dressColor);
        }
    }

    for (int r = 0; r < rings; ++r) {
        for (int s = 0; s < sectors; ++s) {
            unsigned int cur = baseIndex + r * (sectors + 1) + s;
            unsigned int next = cur + (sectors + 1);

            inds.push_back(cur);
            inds.push_back(next);
            inds.push_back(cur + 1);

            inds.push_back(cur + 1);
            inds.push_back(next);
            inds.push_back(next + 1);
        }
    }
}

void addCape(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
             const glm::vec3& shoulderPos, float width, float length, const glm::vec4& capeColor) {
    unsigned int baseIndex = static_cast<unsigned int>(verts.size());
    int segments = 8;

    for (int i = 0; i <= segments; ++i) {
        float v = (float)i / segments;
        float y = shoulderPos.y - v * length;
        float z = shoulderPos.z + 0.15f + v * 0.45f; // billowing backwards
        float w = width * (1.0f + v * 0.5f);

        // Left edge
        verts.emplace_back(glm::vec3(shoulderPos.x - w * 0.5f, y, z), glm::vec3(0.0f, 0.2f, 1.0f), glm::vec2(0.0f, v), capeColor);
        // Center
        verts.emplace_back(glm::vec3(shoulderPos.x, y, z + 0.05f), glm::vec3(0.0f, 0.2f, 1.0f), glm::vec2(0.5f, v), capeColor);
        // Right edge
        verts.emplace_back(glm::vec3(shoulderPos.x + w * 0.5f, y, z), glm::vec3(0.0f, 0.2f, 1.0f), glm::vec2(1.0f, v), capeColor);
    }

    for (int i = 0; i < segments; ++i) {
        unsigned int row1 = baseIndex + i * 3;
        unsigned int row2 = row1 + 3;

        inds.push_back(row1); inds.push_back(row2); inds.push_back(row1 + 1);
        inds.push_back(row1 + 1); inds.push_back(row2); inds.push_back(row2 + 1);

        inds.push_back(row1 + 1); inds.push_back(row2 + 1); inds.push_back(row1 + 2);
        inds.push_back(row1 + 2); inds.push_back(row2 + 1); inds.push_back(row2 + 2);
    }
}

void addCrownOrHat(std::vector<Vertex>& verts, std::vector<unsigned int>& inds,
                   const glm::vec3& headTop, int style, const glm::vec4& color) {
    if (style == 1) { // Tall Gothic Crown (Evil Queen)
        addTaperedCylinder(verts, inds, headTop, headTop + glm::vec3(0.0f, 0.45f, 0.0f), 0.32f, 0.38f, 12, color);
    } else if (style == 2) { // Fez (Aladdin)
        addTaperedCylinder(verts, inds, headTop, headTop + glm::vec3(0.0f, 0.25f, -0.05f), 0.20f, 0.16f, 10, color);
    } else if (style == 3) { // Pirate Plumed Hat (Captain Hook)
        addEllipsoid(verts, inds, headTop + glm::vec3(0.0f, 0.15f, 0.0f), glm::vec3(0.65f, 0.15f, 0.55f), 8, 12, color);
    } else if (style == 4) { // Robin Hood peaked cap with feather (Peter Pan)
        addTaperedCylinder(verts, inds, headTop, headTop + glm::vec3(0.0f, 0.30f, 0.15f), 0.30f, 0.05f, 8, color);
    } else { // Tiara / Coronet (Cinderella / Elsa)
        addTaperedCylinder(verts, inds, headTop, headTop + glm::vec3(0.0f, 0.20f, 0.0f), 0.28f, 0.32f, 12, color);
    }
}

// -------------------------------------------------------------
// HERO BUILDERS
// -------------------------------------------------------------

Mesh* createCinderellaMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.97f, 0.88f, 0.82f, 1.0f);
    glm::vec4 hair(0.95f, 0.82f, 0.40f, 1.0f); // Blond
    glm::vec4 dress(0.40f, 0.65f, 0.95f, 1.0f); // Royal Blue
    glm::vec4 silver(0.90f, 0.95f, 1.0f, 1.0f);
    glm::vec4 eyes(0.20f, 0.55f, 0.85f, 1.0f);
    glm::vec4 lips(0.92f, 0.35f, 0.45f, 1.0f);

    // Torso / Bodice
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.35f, 0.0f), glm::vec3(0.28f, 0.32f, 0.22f), 10, 12, dress);
    // Neck
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.62f, 0.0f), glm::vec3(0.0f, 1.78f, 0.0f), 0.10f, 0.09f, 8, skin);
    // Head & Disney Face
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.05f, 0.0f), 0.28f, skin, eyes, lips);
    // Hair Bun & Iconic Blue Satin Headband
    addHairBun(verts, inds, glm::vec3(0.0f, 2.05f, 0.0f), 0.28f, hair);
    addCrownOrHat(verts, inds, glm::vec3(0.0f, 2.22f, 0.0f), 0, dress);

    // Iconic Black Velvet Choker Ribbon
    glm::vec4 black(0.08f, 0.08f, 0.10f, 1.0f);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.70f, 0.0f), glm::vec3(0.0f, 1.74f, 0.0f), 0.105f, 0.105f, 10, black);

    // Opera-gloved Arms
    addTaperedCylinder(verts, inds, glm::vec3(-0.30f, 1.55f, 0.0f), glm::vec3(-0.45f, 1.05f, 0.05f), 0.09f, 0.07f, 8, silver);
    addTaperedCylinder(verts, inds, glm::vec3(0.30f, 1.55f, 0.0f), glm::vec3(0.45f, 1.05f, 0.05f), 0.09f, 0.07f, 8, silver);

    // White Puff-Hip Panniers & Flowing Ballgown Skirt
    addEllipsoid(verts, inds, glm::vec3(-0.34f, 1.02f, 0.0f), glm::vec3(0.24f, 0.22f, 0.26f), 8, 10, silver);
    addEllipsoid(verts, inds, glm::vec3(0.34f, 1.02f, 0.0f), glm::vec3(0.24f, 0.22f, 0.26f), 8, 10, silver);
    addFlowingDress(verts, inds, glm::vec3(0.0f, 1.15f, 0.0f), 0.28f, 0.88f, 1.15f, 10, 16, dress);

    return new Mesh(verts, inds);
}

Mesh* createSnowWhiteMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.98f, 0.92f, 0.90f, 1.0f); // Porcelain skin
    glm::vec4 hair(0.12f, 0.10f, 0.14f, 1.0f); // Ebony hair
    glm::vec4 bodice(0.15f, 0.25f, 0.70f, 1.0f); // Royal Blue
    glm::vec4 skirt(0.98f, 0.85f, 0.20f, 1.0f); // Vibrant Yellow
    glm::vec4 cape(0.85f, 0.15f, 0.20f, 1.0f); // Red cape
    glm::vec4 eyes(0.35f, 0.22f, 0.12f, 1.0f);
    glm::vec4 lips(0.95f, 0.15f, 0.25f, 1.0f); // Rose red lips

    // Bodice & Iconic White High Standing Collar
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.35f, 0.0f), glm::vec3(0.26f, 0.30f, 0.22f), 10, 12, bodice);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.62f, 0.14f), glm::vec3(0.0f, 1.88f, 0.20f), 0.22f, 0.28f, 10, skin);
    // Neck
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.62f, 0.0f), glm::vec3(0.0f, 1.76f, 0.0f), 0.10f, 0.09f, 8, skin);
    // Face & Ebony Wavy Bob Hair
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.02f, 0.0f), 0.28f, skin, eyes, lips);
    addHairBun(verts, inds, glm::vec3(0.0f, 2.02f, 0.0f), 0.28f, hair);
    // Iconic Red Bow Headband
    addEllipsoid(verts, inds, glm::vec3(-0.08f, 2.32f, -0.04f), glm::vec3(0.11f, 0.07f, 0.06f), 6, 8, cape);
    addEllipsoid(verts, inds, glm::vec3(0.08f, 2.32f, -0.04f), glm::vec3(0.11f, 0.07f, 0.06f), 6, 8, cape);

    // Puffed Royal Blue & Red Striped Sleeves
    addSphere(verts, inds, glm::vec3(-0.32f, 1.55f, 0.0f), 0.16f, 8, 10, bodice);
    addSphere(verts, inds, glm::vec3(0.32f, 1.55f, 0.0f), 0.16f, 8, 10, bodice);
    addEllipsoid(verts, inds, glm::vec3(-0.33f, 1.55f, -0.06f), glm::vec3(0.08f, 0.14f, 0.14f), 6, 8, cape);
    addEllipsoid(verts, inds, glm::vec3(0.33f, 1.55f, -0.06f), glm::vec3(0.08f, 0.14f, 0.14f), 6, 8, cape);
    addTaperedCylinder(verts, inds, glm::vec3(-0.32f, 1.45f, 0.0f), glm::vec3(-0.42f, 1.05f, 0.05f), 0.08f, 0.06f, 8, skin);
    addTaperedCylinder(verts, inds, glm::vec3(0.32f, 1.45f, 0.0f), glm::vec3(0.42f, 1.05f, 0.05f), 0.08f, 0.06f, 8, skin);

    // Yellow Skirt & Red Cape
    addFlowingDress(verts, inds, glm::vec3(0.0f, 1.15f, 0.0f), 0.26f, 0.82f, 1.15f, 10, 16, skirt);
    addCape(verts, inds, glm::vec3(0.0f, 1.55f, 0.12f), 0.65f, 1.25f, cape);

    return new Mesh(verts, inds);
}

Mesh* createAladdinMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.85f, 0.68f, 0.52f, 1.0f); // Olive skin
    glm::vec4 hair(0.12f, 0.10f, 0.12f, 1.0f); // Black hair
    glm::vec4 vest(0.52f, 0.18f, 0.55f, 1.0f); // Purple vest
    glm::vec4 pants(0.96f, 0.94f, 0.88f, 1.0f); // Cream harem pants
    glm::vec4 belt(0.92f, 0.75f, 0.15f, 1.0f); // Gold sash
    glm::vec4 fez(0.85f, 0.15f, 0.20f, 1.0f); // Crimson fez
    glm::vec4 eyes(0.25f, 0.18f, 0.10f, 1.0f);
    glm::vec4 lips(0.80f, 0.50f, 0.45f, 1.0f);

    // Torso (Vest over bare chest)
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.38f, 0.0f), glm::vec3(0.30f, 0.35f, 0.22f), 10, 12, vest);
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.38f, -0.06f), glm::vec3(0.16f, 0.30f, 0.18f), 8, 10, skin);

    // Neck & Confident Head
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.68f, 0.0f), glm::vec3(0.0f, 1.82f, 0.0f), 0.11f, 0.10f, 8, skin);
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.08f, 0.0f), 0.28f, skin, eyes, lips);
    addHairBun(verts, inds, glm::vec3(0.0f, 2.08f, 0.0f), 0.28f, hair);
    addCrownOrHat(verts, inds, glm::vec3(0.0f, 2.30f, 0.0f), 2, fez);

    // Athletic Arms
    addTaperedCylinder(verts, inds, glm::vec3(-0.32f, 1.60f, 0.0f), glm::vec3(-0.48f, 1.05f, 0.05f), 0.10f, 0.08f, 8, skin);
    addTaperedCylinder(verts, inds, glm::vec3(0.32f, 1.60f, 0.0f), glm::vec3(0.48f, 1.05f, 0.05f), 0.10f, 0.08f, 8, skin);

    // Golden Sash Belt
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.10f, 0.0f), glm::vec3(0.0f, 1.22f, 0.0f), 0.30f, 0.29f, 10, belt);

    // Baggy Billowing Harem Pants (Left & Right legs)
    addEllipsoid(verts, inds, glm::vec3(-0.20f, 0.65f, 0.0f), glm::vec3(0.24f, 0.50f, 0.24f), 10, 12, pants);
    addEllipsoid(verts, inds, glm::vec3(0.20f, 0.65f, 0.0f), glm::vec3(0.24f, 0.50f, 0.24f), 10, 12, pants);

    // Bare feet
    addSphere(verts, inds, glm::vec3(-0.20f, 0.10f, -0.08f), 0.12f, 6, 8, skin);
    addSphere(verts, inds, glm::vec3(0.20f, 0.10f, -0.08f), 0.12f, 6, 8, skin);

    return new Mesh(verts, inds);
}

Mesh* createRapunzelMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.97f, 0.88f, 0.82f, 1.0f);
    glm::vec4 hair(0.98f, 0.88f, 0.35f, 1.0f); // 70-foot Golden Hair
    glm::vec4 dress(0.68f, 0.40f, 0.75f, 1.0f); // Lilac / Purple
    glm::vec4 pink(0.95f, 0.65f, 0.78f, 1.0f);
    glm::vec4 eyes(0.25f, 0.65f, 0.35f, 1.0f); // Emerald green eyes
    glm::vec4 lips(0.92f, 0.40f, 0.48f, 1.0f);

    // Corset Dress
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.35f, 0.0f), glm::vec3(0.27f, 0.32f, 0.22f), 10, 12, dress);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.62f, 0.0f), glm::vec3(0.0f, 1.76f, 0.0f), 0.10f, 0.09f, 8, skin);

    // Face & Radiant Expression
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.02f, 0.0f), 0.28f, skin, eyes, lips);
    // Extravagant Long Golden Braid with Colorful Flowers
    addLongHairBraids(verts, inds, glm::vec3(0.0f, 2.02f, 0.0f), 0.28f, hair);
    glm::vec4 flower1(0.95f, 0.35f, 0.65f, 1.0f);
    glm::vec4 flower2(0.35f, 0.78f, 0.95f, 1.0f);
    addSphere(verts, inds, glm::vec3(0.06f, 1.65f, 0.28f), 0.07f, 6, 8, flower1);
    addSphere(verts, inds, glm::vec3(-0.06f, 1.35f, 0.32f), 0.07f, 6, 8, flower2);
    addSphere(verts, inds, glm::vec3(0.05f, 1.05f, 0.30f), 0.07f, 6, 8, flower1);

    // Lilac Puff Sleeves & Arms
    addSphere(verts, inds, glm::vec3(-0.30f, 1.52f, 0.0f), 0.14f, 8, 10, pink);
    addSphere(verts, inds, glm::vec3(0.30f, 1.52f, 0.0f), 0.14f, 8, 10, pink);
    addTaperedCylinder(verts, inds, glm::vec3(-0.30f, 1.42f, 0.0f), glm::vec3(-0.42f, 1.02f, 0.05f), 0.08f, 0.06f, 8, skin);
    addTaperedCylinder(verts, inds, glm::vec3(0.30f, 1.42f, 0.0f), glm::vec3(0.42f, 1.02f, 0.05f), 0.08f, 0.06f, 8, skin);

    // Flowing Lilac Skirt
    addFlowingDress(verts, inds, glm::vec3(0.0f, 1.15f, 0.0f), 0.27f, 0.78f, 1.15f, 10, 16, dress);

    return new Mesh(verts, inds);
}

Mesh* createSimbaMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 tawny(0.88f, 0.65f, 0.28f, 1.0f); // Golden Lion fur
    glm::vec4 belly(0.96f, 0.85f, 0.60f, 1.0f);
    glm::vec4 mane(0.68f, 0.22f, 0.12f, 1.0f);  // Crimson/Auburn Mane
    glm::vec4 eyes(0.95f, 0.60f, 0.10f, 1.0f);  // Amber eyes
    glm::vec4 nose(0.85f, 0.35f, 0.35f, 1.0f);  // Pink lion nose

    // Quadruped / Running Lion Anatomy
    // Muscular Torso & Flank
    addEllipsoid(verts, inds, glm::vec3(0.0f, 0.95f, 0.10f), glm::vec3(0.38f, 0.36f, 0.65f), 10, 14, tawny);
    addEllipsoid(verts, inds, glm::vec3(0.0f, 0.82f, 0.10f), glm::vec3(0.30f, 0.25f, 0.55f), 8, 12, belly);

    // Powerful Shoulders & Magnificent Flowing Mane
    addSphere(verts, inds, glm::vec3(0.0f, 1.25f, -0.40f), 0.52f, 12, 14, mane);

    // Lion Head & Muzzle
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.35f, -0.72f), glm::vec3(0.26f, 0.26f, 0.30f), 10, 12, tawny);
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.22f, -0.92f), glm::vec3(0.18f, 0.14f, 0.22f), 8, 10, belly);
    addSphere(verts, inds, glm::vec3(0.0f, 1.30f, -1.02f), 0.08f, 6, 8, nose);

    // Amber Eyes
    addSphere(verts, inds, glm::vec3(-0.14f, 1.42f, -0.86f), 0.06f, 5, 6, eyes);
    addSphere(verts, inds, glm::vec3(0.14f, 1.42f, -0.86f), 0.06f, 5, 6, eyes);

    // Lion Ears
    addSphere(verts, inds, glm::vec3(-0.25f, 1.62f, -0.60f), 0.10f, 6, 8, tawny);
    addSphere(verts, inds, glm::vec3(0.25f, 1.62f, -0.60f), 0.10f, 6, 8, tawny);

    // 4 Powerful Paws / Legs
    addTaperedCylinder(verts, inds, glm::vec3(-0.26f, 0.95f, -0.35f), glm::vec3(-0.28f, 0.15f, -0.35f), 0.13f, 0.11f, 8, tawny);
    addTaperedCylinder(verts, inds, glm::vec3(0.26f, 0.95f, -0.35f), glm::vec3(0.28f, 0.15f, -0.35f), 0.13f, 0.11f, 8, tawny);
    addTaperedCylinder(verts, inds, glm::vec3(-0.24f, 0.95f, 0.45f), glm::vec3(-0.26f, 0.15f, 0.45f), 0.14f, 0.11f, 8, tawny);
    addTaperedCylinder(verts, inds, glm::vec3(0.24f, 0.95f, 0.45f), glm::vec3(0.26f, 0.15f, 0.45f), 0.14f, 0.11f, 8, tawny);

    // Animated Lion Tail with Tuft
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.05f, 0.65f), glm::vec3(0.0f, 1.45f, 1.15f), 0.06f, 0.04f, 6, tawny);
    addSphere(verts, inds, glm::vec3(0.0f, 1.48f, 1.18f), 0.12f, 6, 8, mane);

    return new Mesh(verts, inds);
}

Mesh* createArielMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.98f, 0.88f, 0.82f, 1.0f);
    glm::vec4 hair(0.88f, 0.18f, 0.15f, 1.0f); // Bright Crimson Hair
    glm::vec4 shells(0.68f, 0.35f, 0.78f, 1.0f); // Lavender Seashells
    glm::vec4 tail(0.18f, 0.78f, 0.52f, 1.0f); // Iridescent Emerald Tail
    glm::vec4 fin(0.35f, 0.92f, 0.72f, 1.0f); // Translucent Aqua Fin
    glm::vec4 eyes(0.22f, 0.65f, 0.75f, 1.0f); // Aqua marine eyes
    glm::vec4 lips(0.92f, 0.35f, 0.45f, 1.0f);

    // Mermaid Torso & Seashell Bra
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.35f, 0.0f), glm::vec3(0.26f, 0.30f, 0.20f), 10, 12, skin);
    addSphere(verts, inds, glm::vec3(-0.14f, 1.40f, -0.16f), 0.13f, 8, 10, shells);
    addSphere(verts, inds, glm::vec3(0.14f, 1.40f, -0.16f), 0.13f, 8, 10, shells);

    // Neck, Joyful Face & Voluminous Side-Swept Crimson Hair
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.62f, 0.0f), glm::vec3(0.0f, 1.76f, 0.0f), 0.10f, 0.09f, 8, skin);
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.02f, 0.0f), 0.28f, skin, eyes, lips);
    addLongHairBraids(verts, inds, glm::vec3(0.0f, 2.02f, 0.0f), 0.28f, hair);
    // Signature Ariel Swept Bangs & Sea-flower Clip
    addEllipsoid(verts, inds, glm::vec3(-0.12f, 2.26f, -0.18f), glm::vec3(0.22f, 0.12f, 0.16f), 8, 10, hair);
    addSphere(verts, inds, glm::vec3(0.22f, 2.18f, -0.14f), 0.08f, 6, 8, shells);

    // Slender Arms
    addTaperedCylinder(verts, inds, glm::vec3(-0.28f, 1.50f, 0.0f), glm::vec3(-0.45f, 1.02f, 0.05f), 0.08f, 0.06f, 8, skin);
    addTaperedCylinder(verts, inds, glm::vec3(0.28f, 1.50f, 0.0f), glm::vec3(0.45f, 1.02f, 0.05f), 0.08f, 0.06f, 8, skin);

    // Aqua Waist Fin Peplum & Emerald Mermaid Tail
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.15f, 0.0f), glm::vec3(0.32f, 0.10f, 0.24f), 8, 12, fin);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.15f, 0.0f), glm::vec3(0.0f, 0.60f, 0.08f), 0.26f, 0.20f, 10, tail);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 0.60f, 0.08f), glm::vec3(0.0f, 0.15f, 0.22f), 0.20f, 0.11f, 10, tail);

    // Caudal Fin / Tail Flukes
    addEllipsoid(verts, inds, glm::vec3(-0.20f, 0.05f, 0.26f), glm::vec3(0.25f, 0.08f, 0.18f), 8, 10, fin);
    addEllipsoid(verts, inds, glm::vec3(0.20f, 0.05f, 0.26f), glm::vec3(0.25f, 0.08f, 0.18f), 8, 10, fin);

    return new Mesh(verts, inds);
}

Mesh* createPeterPanMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.95f, 0.85f, 0.78f, 1.0f);
    glm::vec4 hair(0.68f, 0.35f, 0.15f, 1.0f); // Auburn/Reddish-brown hair
    glm::vec4 tunic(0.28f, 0.65f, 0.25f, 1.0f); // Forest Green tunic
    glm::vec4 tights(0.38f, 0.75f, 0.32f, 1.0f);
    glm::vec4 feather(0.90f, 0.15f, 0.15f, 1.0f); // Red feather
    glm::vec4 eyes(0.40f, 0.30f, 0.15f, 1.0f);
    glm::vec4 lips(0.85f, 0.50f, 0.45f, 1.0f);

    // Tunic Torso
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.35f, 0.0f), glm::vec3(0.28f, 0.32f, 0.22f), 10, 12, tunic);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.62f, 0.0f), glm::vec3(0.0f, 1.76f, 0.0f), 0.10f, 0.09f, 8, skin);

    // Youthful Face & Peaked Cap
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.02f, 0.0f), 0.28f, skin, eyes, lips);
    addHairBun(verts, inds, glm::vec3(0.0f, 2.02f, 0.0f), 0.28f, hair);
    addCrownOrHat(verts, inds, glm::vec3(0.0f, 2.25f, 0.0f), 4, tunic);
    // Red Feather
    addTaperedCylinder(verts, inds, glm::vec3(-0.15f, 2.35f, 0.05f), glm::vec3(-0.25f, 2.65f, 0.15f), 0.04f, 0.01f, 6, feather);

    // Agile Arms
    addTaperedCylinder(verts, inds, glm::vec3(-0.30f, 1.55f, 0.0f), glm::vec3(-0.45f, 1.05f, 0.05f), 0.09f, 0.07f, 8, skin);
    addTaperedCylinder(verts, inds, glm::vec3(0.30f, 1.55f, 0.0f), glm::vec3(0.45f, 1.05f, 0.05f), 0.09f, 0.07f, 8, skin);

    // Scalloped Tunic Hem
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.15f, 0.0f), glm::vec3(0.0f, 0.88f, 0.0f), 0.28f, 0.36f, 10, tunic);

    // Green Tights & Fairy-tale Shoes
    addTaperedCylinder(verts, inds, glm::vec3(-0.18f, 0.90f, 0.0f), glm::vec3(-0.18f, 0.12f, 0.0f), 0.12f, 0.08f, 8, tights);
    addTaperedCylinder(verts, inds, glm::vec3(0.18f, 0.90f, 0.0f), glm::vec3(0.18f, 0.12f, 0.0f), 0.12f, 0.08f, 8, tights);

    return new Mesh(verts, inds);
}

Mesh* createElsaMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.98f, 0.92f, 0.95f, 1.0f);
    glm::vec4 hair(0.95f, 0.95f, 0.98f, 1.0f); // Platinum Blond
    glm::vec4 dress(0.40f, 0.78f, 0.96f, 1.0f); // Crystalline Ice Blue
    glm::vec4 cape(0.75f, 0.92f, 1.0f, 0.75f);  // Translucent Frost Cape
    glm::vec4 eyes(0.20f, 0.55f, 0.85f, 1.0f);
    glm::vec4 lips(0.85f, 0.35f, 0.50f, 1.0f);

    // Gown Bodice
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.35f, 0.0f), glm::vec3(0.27f, 0.32f, 0.22f), 10, 12, dress);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.62f, 0.0f), glm::vec3(0.0f, 1.76f, 0.0f), 0.10f, 0.09f, 8, skin);

    // Regal Face & Side Braid
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.02f, 0.0f), 0.28f, skin, eyes, lips);
    addHairBun(verts, inds, glm::vec3(0.0f, 2.02f, 0.0f), 0.28f, hair);
    // Elsa Side Braid draping over shoulder
    for (int i = 0; i < 4; ++i) {
        float t = (float)i / 3.0f;
        glm::vec3 bPos = glm::vec3(-0.25f - t * 0.08f, 1.90f - t * 0.75f, -0.10f - t * 0.05f);
        addSphere(verts, inds, bPos, 0.11f - t * 0.02f, 6, 8, hair);
    }

    // Slender Arms in Sheer Sleeves
    addTaperedCylinder(verts, inds, glm::vec3(-0.30f, 1.55f, 0.0f), glm::vec3(-0.45f, 1.05f, 0.05f), 0.08f, 0.06f, 8, dress * 1.1f);
    addTaperedCylinder(verts, inds, glm::vec3(0.30f, 1.55f, 0.0f), glm::vec3(0.45f, 1.05f, 0.05f), 0.08f, 0.06f, 8, dress * 1.1f);

    // Shimmering Slit Gown & Frost Cape
    addFlowingDress(verts, inds, glm::vec3(0.0f, 1.15f, 0.0f), 0.27f, 0.75f, 1.15f, 10, 16, dress);
    addCape(verts, inds, glm::vec3(0.0f, 1.55f, 0.12f), 0.70f, 1.45f, cape);

    return new Mesh(verts, inds);
}

// -------------------------------------------------------------
// VILLAIN BUILDERS
// -------------------------------------------------------------

Mesh* createLadyTremaineMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.92f, 0.85f, 0.80f, 1.0f);
    glm::vec4 hair(0.72f, 0.72f, 0.75f, 1.0f); // Severe Silver-streaked Pompadour
    glm::vec4 dress(0.45f, 0.08f, 0.18f, 1.0f); // Severe High-collared Burgundy
    glm::vec4 green(0.12f, 0.55f, 0.32f, 1.0f); // Brooch
    glm::vec4 eyes(0.20f, 0.40f, 0.25f, 1.0f);
    glm::vec4 lips(0.65f, 0.20f, 0.25f, 1.0f);

    // Torso with High Victorian Stiff Collar
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.45f, 0.0f), glm::vec3(0.32f, 0.38f, 0.24f), 10, 12, dress);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.75f, 0.0f), glm::vec3(0.0f, 2.05f, 0.0f), 0.18f, 0.26f, 10, dress);

    // Severe Haughty Face & Pompadour
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.15f, 0.0f), 0.28f, skin, eyes, lips);
    // Tall Pompadour Hairstyle
    addEllipsoid(verts, inds, glm::vec3(0.0f, 2.52f, -0.05f), glm::vec3(0.28f, 0.35f, 0.28f), 10, 12, hair);

    // Green Brooch
    addSphere(verts, inds, glm::vec3(0.0f, 1.78f, -0.22f), 0.08f, 6, 8, green);

    // Arms reaching menacingly forward
    addTaperedCylinder(verts, inds, glm::vec3(-0.35f, 1.65f, 0.0f), glm::vec3(-0.45f, 1.35f, -0.45f), 0.11f, 0.08f, 8, dress);
    addTaperedCylinder(verts, inds, glm::vec3(0.35f, 1.65f, 0.0f), glm::vec3(0.45f, 1.35f, -0.45f), 0.11f, 0.08f, 8, dress);
    addSphere(verts, inds, glm::vec3(-0.45f, 1.35f, -0.48f), 0.08f, 6, 8, skin);
    addSphere(verts, inds, glm::vec3(0.45f, 1.35f, -0.48f), 0.08f, 6, 8, skin);

    // Imposing Burgundy Skirt
    addFlowingDress(verts, inds, glm::vec3(0.0f, 1.25f, 0.0f), 0.30f, 0.85f, 1.25f, 10, 16, dress);

    return new Mesh(verts, inds);
}

Mesh* createEvilQueenMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.96f, 0.90f, 0.88f, 1.0f);
    glm::vec4 purple(0.32f, 0.10f, 0.45f, 1.0f); // Royal Purple Robe
    glm::vec4 black(0.08f, 0.08f, 0.10f, 1.0f);  // Black Cowl & Velvet Cape
    glm::vec4 gold(0.95f, 0.78f, 0.15f, 1.0f);   // Tall Golden Crown
    glm::vec4 red(0.85f, 0.10f, 0.15f, 1.0f);
    glm::vec4 eyes(0.25f, 0.55f, 0.30f, 1.0f);
    glm::vec4 lips(0.80f, 0.15f, 0.20f, 1.0f);

    // Regal Robe Torso
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.45f, 0.0f), glm::vec3(0.32f, 0.38f, 0.24f), 10, 12, purple);

    // Black Cowl Headpiece & Threatening Face
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.12f, 0.0f), 0.28f, skin, eyes, lips);
    addEllipsoid(verts, inds, glm::vec3(0.0f, 2.15f, 0.05f), glm::vec3(0.31f, 0.32f, 0.31f), 10, 12, black);

    // Tall Gothic 5-Spike Gold Crown
    addCrownOrHat(verts, inds, glm::vec3(0.0f, 2.38f, 0.0f), 1, gold);

    // White High Stand-up Collar behind head
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.75f, 0.12f), glm::vec3(0.0f, 2.35f, 0.18f), 0.28f, 0.42f, 8, glm::vec4(0.98f, 0.98f, 0.98f, 1.0f));

    // Sleeves with draping cuffs
    addTaperedCylinder(verts, inds, glm::vec3(-0.35f, 1.65f, 0.0f), glm::vec3(-0.48f, 1.25f, -0.42f), 0.12f, 0.16f, 8, purple);
    addTaperedCylinder(verts, inds, glm::vec3(0.35f, 1.65f, 0.0f), glm::vec3(0.48f, 1.25f, -0.42f), 0.12f, 0.16f, 8, purple);

    // Flowing Robe & Black Cape
    addFlowingDress(verts, inds, glm::vec3(0.0f, 1.25f, 0.0f), 0.32f, 0.90f, 1.25f, 10, 16, purple);
    addCape(verts, inds, glm::vec3(0.0f, 1.70f, 0.15f), 0.85f, 1.55f, black);

    return new Mesh(verts, inds);
}

Mesh* createJafarMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.80f, 0.62f, 0.48f, 1.0f);
    glm::vec4 black(0.10f, 0.08f, 0.10f, 1.0f); // Sorcerer Robes
    glm::vec4 red(0.75f, 0.08f, 0.15f, 1.0f);   // Crimson Lining
    glm::vec4 gold(0.92f, 0.75f, 0.15f, 1.0f);  // Cobra Headpiece
    glm::vec4 eyes(0.90f, 0.80f, 0.10f, 1.0f);  // Piercing Yellow eyes
    glm::vec4 lips(0.55f, 0.25f, 0.25f, 1.0f);

    // Slender Imposing Sorcerer Robe
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.50f, 0.0f), glm::vec3(0.30f, 0.42f, 0.24f), 10, 12, black);

    // Angular Face & Twisted Goatee
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.20f, 0.0f), 0.28f, skin, eyes, lips);
    // Twisted Black Goatee
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.95f, -0.25f), glm::vec3(0.0f, 1.68f, -0.35f), 0.06f, 0.02f, 6, black);

    // Towering Sorcerer Turban with Ruby & Gold Feather
    addEllipsoid(verts, inds, glm::vec3(0.0f, 2.50f, 0.0f), glm::vec3(0.36f, 0.32f, 0.36f), 10, 12, black);
    addSphere(verts, inds, glm::vec3(0.0f, 2.55f, -0.32f), 0.10f, 6, 8, red);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 2.65f, -0.30f), glm::vec3(0.0f, 3.10f, -0.35f), 0.05f, 0.01f, 6, gold);

    // Imposing Wide Shoulder Epaulettes
    addEllipsoid(verts, inds, glm::vec3(-0.45f, 1.78f, 0.0f), glm::vec3(0.24f, 0.10f, 0.18f), 8, 10, red);
    addEllipsoid(verts, inds, glm::vec3(0.45f, 1.78f, 0.0f), glm::vec3(0.24f, 0.10f, 0.18f), 8, 10, red);

    // Golden Cobra Staff in Hand
    addTaperedCylinder(verts, inds, glm::vec3(0.55f, 0.0f, -0.40f), glm::vec3(0.55f, 2.10f, -0.40f), 0.035f, 0.035f, 6, gold);
    addSphere(verts, inds, glm::vec3(0.55f, 2.15f, -0.40f), 0.12f, 6, 8, gold);

    // Long Flowing Sorcerer Robes & Cape
    addFlowingDress(verts, inds, glm::vec3(0.0f, 1.25f, 0.0f), 0.28f, 0.85f, 1.25f, 10, 16, black);
    addCape(verts, inds, glm::vec3(0.0f, 1.72f, 0.12f), 0.85f, 1.55f, red);

    return new Mesh(verts, inds);
}

Mesh* createMotherGothelMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.94f, 0.84f, 0.78f, 1.0f);
    glm::vec4 hair(0.12f, 0.10f, 0.12f, 1.0f); // Lavish Curly Black Hair
    glm::vec4 dress(0.65f, 0.08f, 0.15f, 1.0f); // Deep Crimson Velvet Gown
    glm::vec4 gold(0.92f, 0.78f, 0.20f, 1.0f);  // Golden buckle & trim
    glm::vec4 eyes(0.30f, 0.20f, 0.12f, 1.0f);
    glm::vec4 lips(0.85f, 0.15f, 0.25f, 1.0f);

    // Crimson Velvet Bodice
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.40f, 0.0f), glm::vec3(0.30f, 0.35f, 0.24f), 10, 12, dress);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.68f, 0.0f), glm::vec3(0.0f, 1.82f, 0.0f), 0.11f, 0.10f, 8, skin);

    // Vain / Cunning Face & Voluminous Curly Hair
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.10f, 0.0f), 0.28f, skin, eyes, lips);
    addLongHairBraids(verts, inds, glm::vec3(0.0f, 2.10f, 0.0f), 0.32f, hair);

    // Bell-shaped Sleeves
    addTaperedCylinder(verts, inds, glm::vec3(-0.35f, 1.62f, 0.0f), glm::vec3(-0.48f, 1.25f, -0.40f), 0.11f, 0.18f, 8, dress);
    addTaperedCylinder(verts, inds, glm::vec3(0.35f, 1.62f, 0.0f), glm::vec3(0.48f, 1.25f, -0.40f), 0.11f, 0.18f, 8, dress);

    // Golden Belt Buckle
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 1.15f, 0.0f), glm::vec3(0.0f, 1.25f, 0.0f), 0.31f, 0.30f, 10, gold);

    // Deep Crimson Velvet Skirt
    addFlowingDress(verts, inds, glm::vec3(0.0f, 1.18f, 0.0f), 0.30f, 0.88f, 1.18f, 10, 16, dress);

    return new Mesh(verts, inds);
}

Mesh* createScarMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 tawny(0.55f, 0.38f, 0.22f, 1.0f); // Dark Tawny Lion body
    glm::vec4 belly(0.72f, 0.58f, 0.40f, 1.0f);
    glm::vec4 mane(0.10f, 0.08f, 0.10f, 1.0f);  // Pitch-black mane
    glm::vec4 eyes(0.45f, 0.75f, 0.20f, 1.0f);  // Toxic Green predatory eyes
    glm::vec4 scarLine(0.85f, 0.20f, 0.20f, 1.0f);

    // Predatory Lion Torso
    addEllipsoid(verts, inds, glm::vec3(0.0f, 0.95f, 0.10f), glm::vec3(0.36f, 0.34f, 0.65f), 10, 14, tawny);
    addEllipsoid(verts, inds, glm::vec3(0.0f, 0.82f, 0.10f), glm::vec3(0.28f, 0.24f, 0.55f), 8, 12, belly);

    // Pitch-black Shaggy Mane
    addSphere(verts, inds, glm::vec3(0.0f, 1.25f, -0.40f), 0.52f, 12, 14, mane);

    // Head, Muzzle & Eye Scar
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.35f, -0.72f), glm::vec3(0.25f, 0.25f, 0.30f), 10, 12, tawny);
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.22f, -0.92f), glm::vec3(0.17f, 0.14f, 0.22f), 8, 10, belly);

    // Toxic Green Eyes
    addSphere(verts, inds, glm::vec3(-0.14f, 1.42f, -0.86f), 0.06f, 5, 6, eyes);
    addSphere(verts, inds, glm::vec3(0.14f, 1.42f, -0.86f), 0.06f, 5, 6, eyes);

    // Signature Scar over left eye
    addTaperedCylinder(verts, inds, glm::vec3(-0.14f, 1.55f, -0.86f), glm::vec3(-0.14f, 1.30f, -0.87f), 0.015f, 0.015f, 4, scarLine);

    // 4 Predatory Legs
    addTaperedCylinder(verts, inds, glm::vec3(-0.26f, 0.95f, -0.35f), glm::vec3(-0.28f, 0.15f, -0.35f), 0.13f, 0.10f, 8, tawny);
    addTaperedCylinder(verts, inds, glm::vec3(0.26f, 0.95f, -0.35f), glm::vec3(0.28f, 0.15f, -0.35f), 0.13f, 0.10f, 8, tawny);
    addTaperedCylinder(verts, inds, glm::vec3(-0.24f, 0.95f, 0.45f), glm::vec3(-0.26f, 0.15f, 0.45f), 0.14f, 0.10f, 8, tawny);
    addTaperedCylinder(verts, inds, glm::vec3(0.24f, 0.95f, 0.45f), glm::vec3(0.26f, 0.15f, 0.45f), 0.14f, 0.10f, 8, tawny);

    return new Mesh(verts, inds);
}

Mesh* createUrsulaMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.72f, 0.65f, 0.85f, 1.0f); // Lavender Sea Witch Skin
    glm::vec4 hair(0.92f, 0.92f, 0.95f, 1.0f); // Wild White Hair
    glm::vec4 dress(0.08f, 0.08f, 0.10f, 1.0f); // Strapless Black Dress
    glm::vec4 tentacle(0.18f, 0.12f, 0.25f, 1.0f); // Dark Indigo tentacles
    glm::vec4 suction(0.68f, 0.35f, 0.78f, 1.0f); // Purple suction cups
    glm::vec4 shell(0.95f, 0.85f, 0.20f, 1.0f); // Golden Nautilus Shell
    glm::vec4 eyes(0.20f, 0.65f, 0.65f, 1.0f);
    glm::vec4 lips(0.85f, 0.10f, 0.20f, 1.0f); // Crimson lipstick

    // Voluminous Torso
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.45f, 0.0f), glm::vec3(0.48f, 0.42f, 0.36f), 10, 14, dress);

    // Lavender Face & Wild Hair
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.15f, 0.0f), 0.32f, skin, eyes, lips);
    // Wild Sea Witch Updo Hair
    for (int i = 0; i < 5; ++i) {
        float angle = (float)i * (2.0f * PI / 5.0f);
        glm::vec3 spike = glm::vec3(std::cos(angle) * 0.25f, 2.65f, std::sin(angle) * 0.25f);
        addTaperedCylinder(verts, inds, glm::vec3(0.0f, 2.35f, 0.0f), spike, 0.20f, 0.04f, 6, hair);
    }

    // Golden Nautilus Shell Necklace
    addSphere(verts, inds, glm::vec3(0.0f, 1.70f, -0.32f), 0.12f, 6, 8, shell);

    // Large Animated Reaching Arms
    addTaperedCylinder(verts, inds, glm::vec3(-0.48f, 1.60f, 0.0f), glm::vec3(-0.65f, 1.30f, -0.45f), 0.16f, 0.11f, 8, skin);
    addTaperedCylinder(verts, inds, glm::vec3(0.48f, 1.60f, 0.0f), glm::vec3(0.65f, 1.30f, -0.45f), 0.16f, 0.11f, 8, skin);

    // 6 Massive Curving Octopus Tentacles
    for (int t = 0; t < 6; ++t) {
        float a = (float)t * (2.0f * PI / 6.0f);
        glm::vec3 root(std::cos(a) * 0.45f, 1.0f, std::sin(a) * 0.45f);
        glm::vec3 mid(std::cos(a) * 0.95f, 0.45f, std::sin(a) * 0.95f);
        glm::vec3 tip(std::cos(a) * 1.35f, 0.10f + std::sin(a * 3.0f) * 0.2f, std::sin(a) * 1.35f);

        addTaperedCylinder(verts, inds, root, mid, 0.22f, 0.14f, 8, tentacle);
        addTaperedCylinder(verts, inds, mid, tip, 0.14f, 0.05f, 8, suction);
    }

    return new Mesh(verts, inds);
}

Mesh* createCaptainHookMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.92f, 0.80f, 0.72f, 1.0f);
    glm::vec4 coat(0.78f, 0.10f, 0.18f, 1.0f); // Crimson Velvet Frock Coat
    glm::vec4 gold(0.92f, 0.78f, 0.15f, 1.0f); // Gold Lace Trim
    glm::vec4 cravat(0.96f, 0.96f, 0.98f, 1.0f); // White Cravat
    glm::vec4 steel(0.85f, 0.88f, 0.92f, 1.0f); // Polished Steel Hook
    glm::vec4 eyes(0.20f, 0.15f, 0.12f, 1.0f);
    glm::vec4 lips(0.70f, 0.35f, 0.35f, 1.0f);

    // Frock Coat Torso
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.45f, 0.0f), glm::vec3(0.32f, 0.38f, 0.24f), 10, 12, coat);
    // White Ruffled Cravat
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.68f, -0.18f), glm::vec3(0.16f, 0.18f, 0.12f), 8, 10, cravat);

    // Aristocratic Face with Thin Black Mustache
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.12f, 0.0f), 0.28f, skin, eyes, lips);
    // Thin Curled Mustache
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.95f, -0.26f), glm::vec3(0.24f, 0.04f, 0.04f), 6, 8, glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));

    // Wide-Brimmed Plumed Hat
    addCrownOrHat(verts, inds, glm::vec3(0.0f, 2.32f, 0.0f), 3, coat);
    addSphere(verts, inds, glm::vec3(-0.35f, 2.45f, 0.15f), 0.18f, 6, 8, cravat); // Big white feather

    // Right Arm with Gold Cuff
    addTaperedCylinder(verts, inds, glm::vec3(0.35f, 1.60f, 0.0f), glm::vec3(0.48f, 1.20f, -0.35f), 0.11f, 0.08f, 8, coat);
    // Left Arm with Polished Steel Hook
    addTaperedCylinder(verts, inds, glm::vec3(-0.35f, 1.60f, 0.0f), glm::vec3(-0.48f, 1.25f, -0.35f), 0.11f, 0.08f, 8, coat);
    // Curved Steel Hook
    addTaperedCylinder(verts, inds, glm::vec3(-0.48f, 1.25f, -0.35f), glm::vec3(-0.48f, 1.05f, -0.50f), 0.04f, 0.02f, 6, steel);
    addTaperedCylinder(verts, inds, glm::vec3(-0.48f, 1.05f, -0.50f), glm::vec3(-0.48f, 1.18f, -0.60f), 0.02f, 0.005f, 6, steel);

    // Frock Coat Skirts & Boots
    addFlowingDress(verts, inds, glm::vec3(0.0f, 1.20f, 0.0f), 0.32f, 0.65f, 0.85f, 8, 12, coat);

    return new Mesh(verts, inds);
}

Mesh* createPrinceHansMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 skin(0.96f, 0.88f, 0.82f, 1.0f);
    glm::vec4 hair(0.55f, 0.28f, 0.14f, 1.0f); // Auburn hair & sideburns
    glm::vec4 coat(0.96f, 0.96f, 0.98f, 1.0f); // Formal White Military Dress Coat
    glm::vec4 pants(0.25f, 0.28f, 0.35f, 1.0f); // Gray/Navy trousers
    glm::vec4 gold(0.92f, 0.78f, 0.15f, 1.0f);  // Epaulettes
    glm::vec4 red(0.78f, 0.15f, 0.20f, 1.0f);   // Crimson cravat
    glm::vec4 eyes(0.20f, 0.45f, 0.35f, 1.0f);
    glm::vec4 lips(0.85f, 0.45f, 0.45f, 1.0f);

    // Military Coat Torso
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.45f, 0.0f), glm::vec3(0.32f, 0.38f, 0.24f), 10, 12, coat);
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.68f, -0.16f), glm::vec3(0.12f, 0.14f, 0.10f), 8, 10, red);

    // Handsome Deceptive Face & Sideburns
    addDisneyFace(verts, inds, glm::vec3(0.0f, 2.12f, 0.0f), 0.28f, skin, eyes, lips);
    addHairBun(verts, inds, glm::vec3(0.0f, 2.12f, 0.0f), 0.28f, hair);

    // Gold Military Shoulder Epaulettes
    addEllipsoid(verts, inds, glm::vec3(-0.42f, 1.72f, 0.0f), glm::vec3(0.16f, 0.06f, 0.14f), 8, 10, gold);
    addEllipsoid(verts, inds, glm::vec3(0.42f, 1.72f, 0.0f), glm::vec3(0.16f, 0.06f, 0.14f), 8, 10, gold);

    // Reaching Arms
    addTaperedCylinder(verts, inds, glm::vec3(-0.35f, 1.62f, 0.0f), glm::vec3(-0.48f, 1.25f, -0.38f), 0.10f, 0.08f, 8, coat);
    addTaperedCylinder(verts, inds, glm::vec3(0.35f, 1.62f, 0.0f), glm::vec3(0.48f, 1.25f, -0.38f), 0.10f, 0.08f, 8, coat);

    // Formal Trousers & Boots
    addTaperedCylinder(verts, inds, glm::vec3(-0.18f, 1.10f, 0.0f), glm::vec3(-0.18f, 0.10f, 0.0f), 0.13f, 0.09f, 8, pants);
    addTaperedCylinder(verts, inds, glm::vec3(0.18f, 1.10f, 0.0f), glm::vec3(0.18f, 0.10f, 0.0f), 0.13f, 0.09f, 8, pants);

    return new Mesh(verts, inds);
}

// -------------------------------------------------------------
// ENVIRONMENT & GAMEPLAY BUILDERS
// -------------------------------------------------------------

Mesh* createRoadSegmentMesh(float length, float width, const glm::vec4& roadColor, const glm::vec4& borderColor) {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    float halfW = width * 0.5f;
    float borderW = 0.5f;

    // Road surface
    verts.emplace_back(glm::vec3(-halfW, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(0.0f, 0.0f), roadColor);
    verts.emplace_back(glm::vec3(halfW, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(1.0f, 0.0f), roadColor);
    verts.emplace_back(glm::vec3(halfW, 0.0f, -length), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(1.0f, length / 4.0f), roadColor);
    verts.emplace_back(glm::vec3(-halfW, 0.0f, -length), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(0.0f, length / 4.0f), roadColor);

    inds.push_back(0); inds.push_back(1); inds.push_back(2);
    inds.push_back(0); inds.push_back(2); inds.push_back(3);

    // Left Kerb Border
    unsigned int bLeft = static_cast<unsigned int>(verts.size());
    verts.emplace_back(glm::vec3(-halfW - borderW, 0.15f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(0.0f, 0.0f), borderColor);
    verts.emplace_back(glm::vec3(-halfW, 0.15f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(1.0f, 0.0f), borderColor);
    verts.emplace_back(glm::vec3(-halfW, 0.15f, -length), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(1.0f, 1.0f), borderColor);
    verts.emplace_back(glm::vec3(-halfW - borderW, 0.15f, -length), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(0.0f, 1.0f), borderColor);

    inds.push_back(bLeft + 0); inds.push_back(bLeft + 1); inds.push_back(bLeft + 2);
    inds.push_back(bLeft + 0); inds.push_back(bLeft + 2); inds.push_back(bLeft + 3);

    // Right Kerb Border
    unsigned int bRight = static_cast<unsigned int>(verts.size());
    verts.emplace_back(glm::vec3(halfW, 0.15f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(0.0f, 0.0f), borderColor);
    verts.emplace_back(glm::vec3(halfW + borderW, 0.15f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(1.0f, 0.0f), borderColor);
    verts.emplace_back(glm::vec3(halfW + borderW, 0.15f, -length), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(1.0f, 1.0f), borderColor);
    verts.emplace_back(glm::vec3(halfW, 0.15f, -length), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(0.0f, 1.0f), borderColor);

    inds.push_back(bRight + 0); inds.push_back(bRight + 1); inds.push_back(bRight + 2);
    inds.push_back(bRight + 0); inds.push_back(bRight + 2); inds.push_back(bRight + 3);

    return new Mesh(verts, inds);
}

Mesh* createHurdleObstacleMesh(const glm::vec4& color) {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    // Category A: Low Hurdle (jump over) - e.g. Royal bench / enchanted log / dune crate
    addTaperedCylinder(verts, inds, glm::vec3(-1.1f, 0.0f, 0.0f), glm::vec3(-1.1f, 0.65f, 0.0f), 0.12f, 0.12f, 8, color * 0.8f);
    addTaperedCylinder(verts, inds, glm::vec3(1.1f, 0.0f, 0.0f), glm::vec3(1.1f, 0.65f, 0.0f), 0.12f, 0.12f, 8, color * 0.8f);
    // Crossbar
    addTaperedCylinder(verts, inds, glm::vec3(-1.2f, 0.55f, 0.0f), glm::vec3(1.2f, 0.55f, 0.0f), 0.14f, 0.14f, 8, color);

    return new Mesh(verts, inds);
}

Mesh* createOverheadObstacleMesh(const glm::vec4& color) {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    // Category B: Overhead Barrier (slide under) - e.g. enchanted branch, bazaar canopy beam
    // High bar at Y = 1.6f - 2.2f with clear space underneath
    addTaperedCylinder(verts, inds, glm::vec3(-1.3f, 0.0f, 0.0f), glm::vec3(-1.3f, 2.3f, 0.0f), 0.12f, 0.12f, 8, color * 0.7f);
    addTaperedCylinder(verts, inds, glm::vec3(1.3f, 0.0f, 0.0f), glm::vec3(1.3f, 2.3f, 0.0f), 0.12f, 0.12f, 8, color * 0.7f);
    // Overhead beam
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.85f, 0.0f), glm::vec3(1.4f, 0.28f, 0.25f), 8, 12, color);

    return new Mesh(verts, inds);
}

Mesh* createBlockerObstacleMesh(const glm::vec4& color) {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    // Category C: Full Blocker (switch lanes) - e.g. Carriage, boulder, stone pillar
    addEllipsoid(verts, inds, glm::vec3(0.0f, 1.25f, 0.0f), glm::vec3(0.95f, 1.25f, 0.85f), 12, 16, color);
    addSphere(verts, inds, glm::vec3(0.0f, 2.45f, 0.0f), 0.35f, 8, 10, color * 1.2f);

    return new Mesh(verts, inds);
}

Mesh* createCollectibleMesh(int worldIndex) {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    switch (worldIndex) {
        case 0: { // Cinderella: Glass Slipper
            glm::vec4 glass(0.75f, 0.92f, 1.0f, 0.9f);
            addEllipsoid(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.18f, 0.10f, 0.38f), 8, 12, glass);
            addTaperedCylinder(verts, inds, glm::vec3(0.0f, -0.05f, 0.25f), glm::vec3(0.0f, -0.32f, 0.25f), 0.06f, 0.02f, 6, glass);
            break;
        }
        case 1: { // Snow White: Ruby Apple
            glm::vec4 red(0.95f, 0.10f, 0.15f, 1.0f);
            glm::vec4 green(0.20f, 0.80f, 0.20f, 1.0f);
            addSphere(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), 0.30f, 10, 12, red);
            addTaperedCylinder(verts, inds, glm::vec3(0.0f, 0.25f, 0.0f), glm::vec3(0.05f, 0.45f, 0.0f), 0.03f, 0.02f, 6, green);
            break;
        }
        case 2: { // Aladdin: Magic Lamp
            glm::vec4 gold(0.98f, 0.82f, 0.15f, 1.0f);
            addEllipsoid(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.24f, 0.16f, 0.36f), 8, 12, gold);
            addTaperedCylinder(verts, inds, glm::vec3(0.0f, 0.05f, -0.30f), glm::vec3(0.0f, 0.22f, -0.55f), 0.08f, 0.03f, 8, gold);
            break;
        }
        case 3: { // Tangled: Sun Crest Lantern
            glm::vec4 lantern(1.0f, 0.85f, 0.25f, 1.0f);
            addTaperedCylinder(verts, inds, glm::vec3(0.0f, -0.25f, 0.0f), glm::vec3(0.0f, 0.25f, 0.0f), 0.25f, 0.25f, 8, lantern);
            break;
        }
        case 4: { // Lion King: Golden Sun Emblem
            glm::vec4 sun(1.0f, 0.75f, 0.10f, 1.0f);
            addSphere(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), 0.25f, 8, 10, sun);
            break;
        }
        case 5: { // Little Mermaid: Golden Trident
            glm::vec4 gold(0.95f, 0.82f, 0.15f, 1.0f);
            addTaperedCylinder(verts, inds, glm::vec3(0.0f, -0.35f, 0.0f), glm::vec3(0.0f, 0.35f, 0.0f), 0.04f, 0.04f, 6, gold);
            addSphere(verts, inds, glm::vec3(0.0f, 0.35f, 0.0f), 0.15f, 6, 8, gold);
            break;
        }
        case 6: { // Peter Pan: Pixie Dust Bottle
            glm::vec4 dust(0.40f, 0.95f, 0.85f, 1.0f);
            addEllipsoid(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.20f, 0.28f, 0.20f), 8, 10, dust);
            break;
        }
        default: { // Frozen: Ice Crystal Snowflake
            glm::vec4 ice(0.70f, 0.92f, 1.0f, 1.0f);
            addSphere(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), 0.28f, 8, 10, ice);
            break;
        }
    }

    return new Mesh(verts, inds);
}

Mesh* createPowerUpMesh(int powerUpType) {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    switch (powerUpType) {
        case 0: { // Magic Shield
            glm::vec4 cyan(0.35f, 0.85f, 1.0f, 0.8f);
            addSphere(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), 0.45f, 12, 14, cyan);
            break;
        }
        case 1: { // Magic Carpet Dash
            glm::vec4 purple(0.75f, 0.25f, 0.85f, 1.0f);
            addEllipsoid(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.55f, 0.05f, 0.75f), 8, 10, purple);
            break;
        }
        case 2: { // Score Multiplier Star
            glm::vec4 yellow(1.0f, 0.90f, 0.15f, 1.0f);
            addSphere(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), 0.40f, 10, 12, yellow);
            break;
        }
        case 3: { // Magnet
            glm::vec4 red(0.92f, 0.15f, 0.20f, 1.0f);
            addTaperedCylinder(verts, inds, glm::vec3(-0.35f, -0.30f, 0.0f), glm::vec3(-0.35f, 0.30f, 0.0f), 0.10f, 0.10f, 6, red);
            addTaperedCylinder(verts, inds, glm::vec3(0.35f, -0.30f, 0.0f), glm::vec3(0.35f, 0.30f, 0.0f), 0.10f, 0.10f, 6, red);
            addEllipsoid(verts, inds, glm::vec3(0.0f, 0.30f, 0.0f), glm::vec3(0.38f, 0.15f, 0.10f), 6, 8, red);
            break;
        }
        default: { // Extra Life Heart (PowerUpType::Heart == 4)
            glm::vec4 heartRed(0.98f, 0.12f, 0.30f, 1.0f);
            glm::vec4 heartGlow(1.0f, 0.85f, 0.35f, 1.0f);
            // Left & right plump heart lobes
            addSphere(verts, inds, glm::vec3(-0.20f, 0.18f, 0.0f), 0.24f, 10, 12, heartRed);
            addSphere(verts, inds, glm::vec3(0.20f, 0.18f, 0.0f), 0.24f, 10, 12, heartRed);
            // Center & tapered bottom tip
            addEllipsoid(verts, inds, glm::vec3(0.0f, -0.02f, 0.0f), glm::vec3(0.36f, 0.28f, 0.22f), 10, 12, heartRed);
            addTaperedCylinder(verts, inds, glm::vec3(0.0f, 0.05f, 0.0f), glm::vec3(0.0f, -0.42f, 0.0f), 0.30f, 0.02f, 10, heartRed);
            // Golden sparkle halo ring on top
            addSphere(verts, inds, glm::vec3(0.0f, 0.45f, 0.0f), 0.08f, 6, 8, heartGlow);
            break;
        }
    }

    return new Mesh(verts, inds);
}

Mesh* createCastleTowerMesh(const glm::vec4& stoneColor, const glm::vec4& roofColor) {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    // Tower base shaft
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 9.0f, 0.0f), 1.8f, 1.6f, 12, stoneColor);
    // Overhanging battlements
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 9.0f, 0.0f), glm::vec3(0.0f, 10.2f, 0.0f), 2.1f, 2.1f, 12, stoneColor * 1.1f);
    // Conical fairy-tale roof spire
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 10.2f, 0.0f), glm::vec3(0.0f, 14.5f, 0.0f), 2.2f, 0.1f, 12, roofColor);

    return new Mesh(verts, inds);
}

Mesh* createEnchantedTreeMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 bark(0.42f, 0.28f, 0.18f, 1.0f);
    glm::vec4 canopy(0.18f, 0.55f, 0.25f, 1.0f);

    // Trunk
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 4.5f, 0.0f), 0.7f, 0.45f, 8, bark);
    // Foliage canopy
    addEllipsoid(verts, inds, glm::vec3(0.0f, 5.5f, 0.0f), glm::vec3(2.4f, 1.8f, 2.4f), 10, 12, canopy);
    addEllipsoid(verts, inds, glm::vec3(0.0f, 6.8f, 0.0f), glm::vec3(1.8f, 1.4f, 1.8f), 8, 10, canopy * 1.1f);

    return new Mesh(verts, inds);
}

Mesh* createIceSpireMesh() {
    std::vector<Vertex> verts;
    std::vector<unsigned int> inds;

    glm::vec4 ice(0.75f, 0.90f, 1.0f, 0.85f);
    addTaperedCylinder(verts, inds, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 8.5f, 0.0f), 1.4f, 0.1f, 6, ice);

    return new Mesh(verts, inds);
}

} // namespace OrganicMesh
