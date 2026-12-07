#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "../Engine/Mesh.h"
#include "../Engine/Shader.h"
#include "../Player/Player.h"
#include <glm/glm.hpp>

enum class ObstacleCategory {
    LowHurdle,   // Category A: Must Jump
    Overhead,    // Category B: Must Slide
    FullBlocker  // Category C: Must Switch Lanes
};

class Obstacle {
public:
    Obstacle(ObstacleCategory category, int lane, float zPos, int worldIndex);
    ~Obstacle();

    void update(float dt);
    void render(const Shader& shader) const;

    AABB getBoundingBox() const;
    ObstacleCategory getCategory() const { return m_category; }
    int getLane() const { return m_lane; }
    float getZ() const { return m_z; }
    bool isPassed() const { return m_passed; }
    void markPassed() { m_passed = true; }

private:
    ObstacleCategory m_category;
    int m_lane;
    float m_z;
    int m_worldIndex;
    bool m_passed;
    Mesh* m_mesh;
};

#endif // OBSTACLE_H
