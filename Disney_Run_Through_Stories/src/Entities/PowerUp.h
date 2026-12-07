#ifndef POWERUP_H
#define POWERUP_H

#include "../Engine/Mesh.h"
#include "../Engine/Shader.h"
#include "../Player/Player.h"
#include <glm/glm.hpp>

enum class PowerUpType {
    Shield = 0,
    CarpetDash = 1,
    Multiplier = 2,
    Magnet = 3,
    Heart = 4
};

class PowerUp {
public:
    PowerUp(PowerUpType type, int lane, float zPos);
    ~PowerUp();

    void update(float dt);
    void render(const Shader& shader) const;

    bool checkCollision(const AABB& playerBox) const;
    bool isCollected() const { return m_collected; }
    void collect() { m_collected = true; }
    PowerUpType getType() const { return m_type; }
    float getZ() const { return m_z; }

private:
    PowerUpType m_type;
    int m_lane;
    float m_z;
    glm::vec3 m_currentPos;
    float m_rotation;
    float m_bobOffset;
    bool m_collected;
    Mesh* m_mesh;
};

#endif // POWERUP_H
