#include "Collectible.h"
#include "../Engine/OrganicMesh.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

const float LANE_WIDTH = 2.5f;

Collectible::Collectible(int lane, float zPos, int worldIndex)
    : m_lane(lane),
      m_z(zPos),
      m_worldIndex(worldIndex),
      m_currentPos(lane * LANE_WIDTH, 0.95f, zPos),
      m_rotation(0.0f),
      m_bobOffset(0.0f),
      m_collected(false),
      m_mesh(nullptr)
{
    m_mesh = OrganicMesh::createCollectibleMesh(worldIndex);
}

Collectible::~Collectible() {
    if (m_mesh) {
        delete m_mesh;
    }
}

void Collectible::update(float dt, const glm::vec3& playerPos, bool magnetActive) {
    if (m_collected) return;

    m_rotation += dt * 3.6f;
    m_bobOffset = std::sin(m_rotation * 1.5f) * 0.16f;

    // Magnetic attraction to player
    if (magnetActive) {
        float distToPlayer = glm::distance(m_currentPos, playerPos);
        if (distToPlayer < 9.5f) {
            glm::vec3 dir = glm::normalize(playerPos - m_currentPos);
            m_currentPos += dir * dt * 18.0f;
        }
    }
}

bool Collectible::checkCollision(const AABB& playerBox) const {
    if (m_collected) return false;

    AABB box;
    box.min = m_currentPos + glm::vec3(-0.45f, -0.45f + m_bobOffset, -0.45f);
    box.max = m_currentPos + glm::vec3(0.45f, 0.45f + m_bobOffset, 0.45f);

    return playerBox.intersects(box);
}

void Collectible::render(const Shader& shader) const {
    if (m_collected || !m_mesh) return;

    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(m_currentPos.x, m_currentPos.y + m_bobOffset, m_currentPos.z));
    model = glm::rotate(model, m_rotation, glm::vec3(0.0f, 1.0f, 0.0f));

    shader.setMat4("u_Model", model);
    m_mesh->draw();
}
