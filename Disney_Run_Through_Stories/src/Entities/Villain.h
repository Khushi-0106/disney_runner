#ifndef VILLAIN_H
#define VILLAIN_H

#include "../Engine/Mesh.h"
#include "../Engine/Shader.h"
#include <glm/glm.hpp>
#include <string>

enum class VillainTier {
    Safe,
    Warning,
    Critical,
    Caught
};

class Villain {
public:
    Villain();
    ~Villain();

    void init(int villainIndex);
    void reset();
    void update(float dt, const glm::vec3& playerPos, bool playerStumbled);
    void render(const Shader& shader) const;

    void surgeForward(float penaltyDistance);
    void forceCatch();

    VillainTier getTier() const { return m_currentTier; }
    float getDistanceToPlayer() const { return m_chaseDistance; }
    glm::vec3 getPosition() const { return m_position; }
    bool isPlayerCaught() const { return m_currentTier == VillainTier::Caught; }

    void setVillain(int index);
    int getVillainIndex() const { return m_villainIndex; }

private:
    int m_villainIndex;
    Mesh* m_villainMesh;

    glm::vec3 m_position;
    float m_laneX;
    float m_chaseDistance;
    float m_maxDistance;
    float m_reachAnimationTime;
    float m_strideCycle;

    VillainTier m_currentTier;
    VillainTier m_lastTier;

    void loadVillainMesh();
    void updateTier();
};

#endif // VILLAIN_H
