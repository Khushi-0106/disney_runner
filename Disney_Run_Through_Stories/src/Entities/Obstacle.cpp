#include "Obstacle.h"
#include "../Engine/OrganicMesh.h"
#include <glm/gtc/matrix_transform.hpp>

const float LANE_WIDTH = 2.5f;

Obstacle::Obstacle(ObstacleCategory category, int lane, float zPos, int worldIndex)
    : m_category(category), m_lane(lane), m_z(zPos), m_worldIndex(worldIndex), m_passed(false), m_mesh(nullptr)
{
    glm::vec4 color(0.85f, 0.45f, 0.25f, 1.0f);
    // World specific obstacle color nuances
    switch (m_worldIndex) {
        case 0: color = glm::vec4(0.88f, 0.75f, 0.52f, 1.0f); break; // Cinderella: Royal Gold & Marble
        case 1: color = glm::vec4(0.45f, 0.28f, 0.18f, 1.0f); break; // Snow White: Enchanted Timber
        case 2: color = glm::vec4(0.85f, 0.55f, 0.25f, 1.0f); break; // Aladdin: Terracotta & Sandstone
        case 3: color = glm::vec4(0.65f, 0.45f, 0.35f, 1.0f); break; // Tangled: Corona Stonework
        case 4: color = glm::vec4(0.72f, 0.52f, 0.28f, 1.0f); break; // Lion King: Savannah Acacia
        case 5: color = glm::vec4(0.35f, 0.65f, 0.75f, 1.0f); break; // Mermaid: Coral Reef
        case 6: color = glm::vec4(0.55f, 0.38f, 0.22f, 1.0f); break; // Peter Pan: Galleon Planks
        default: color = glm::vec4(0.68f, 0.85f, 0.96f, 1.0f); break;// Frozen: Blue Glacial Ice
    }

    if (m_category == ObstacleCategory::LowHurdle) {
        m_mesh = OrganicMesh::createHurdleObstacleMesh(color);
    } else if (m_category == ObstacleCategory::Overhead) {
        m_mesh = OrganicMesh::createOverheadObstacleMesh(color);
    } else {
        m_mesh = OrganicMesh::createBlockerObstacleMesh(color);
    }
}

Obstacle::~Obstacle() {
    if (m_mesh) {
        delete m_mesh;
    }
}

void Obstacle::update(float dt) {
    // Static along world Z
}

AABB Obstacle::getBoundingBox() const {
    AABB box;
    float posX = m_lane * LANE_WIDTH;

    if (m_category == ObstacleCategory::LowHurdle) {
        box.min = glm::vec3(posX - 1.1f, 0.0f, m_z - 0.25f);
        box.max = glm::vec3(posX + 1.1f, 0.75f, m_z + 0.25f);
    } else if (m_category == ObstacleCategory::Overhead) {
        // Space under 1.25m is clear for sliding!
        box.min = glm::vec3(posX - 1.1f, 1.25f, m_z - 0.25f);
        box.max = glm::vec3(posX + 1.1f, 2.45f, m_z + 0.25f);
    } else { // Full blocker
        box.min = glm::vec3(posX - 1.1f, 0.0f, m_z - 0.65f);
        box.max = glm::vec3(posX + 1.1f, 2.75f, m_z + 0.65f);
    }

    return box;
}

void Obstacle::render(const Shader& shader) const {
    if (!m_mesh) return;

    glm::mat4 model(1.0f);
    float posX = m_lane * LANE_WIDTH;
    model = glm::translate(model, glm::vec3(posX, 0.0f, m_z));

    shader.setMat4("u_Model", model);
    m_mesh->draw();
}
