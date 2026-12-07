#ifndef COLLECTIBLE_H
#define COLLECTIBLE_H

#include "../Engine/Mesh.h"
#include "../Engine/Shader.h"
#include "../Player/Player.h"
#include <glm/glm.hpp>

class Collectible {
public:
    Collectible(int lane, float zPos, int worldIndex);
    ~Collectible();

    void update(float dt, const glm::vec3& playerPos, bool magnetActive);
    void render(const Shader& shader) const;

    bool checkCollision(const AABB& playerBox) const;
    bool isCollected() const { return m_collected; }
    void collect() { m_collected = true; }
    float getZ() const { return m_z; }

private:
    int m_lane;
    float m_z;
    int m_worldIndex;
    glm::vec3 m_currentPos;
    float m_rotation;
    float m_bobOffset;
    bool m_collected;
    Mesh* m_mesh;
};

#endif // COLLECTIBLE_H
