#include "PowerUp.h"
#include "../Engine/OrganicMesh.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

const float LANE_WIDTH = 2.5f;

PowerUp::PowerUp(PowerUpType type, int lane, float zPos)
    : m_type(type),
      m_lane(lane),
      m_z(zPos),
      m_currentPos(lane * LANE_WIDTH, 1.15f, zPos),
      m_rotation(0.0f),
      m_bobOffset(0.0f),
      m_collected(false),
      m_mesh(nullptr)
{
    m_mesh = OrganicMesh::createPowerUpMesh(static_cast<int>(type));
}

PowerUp::~PowerUp() {
    if (m_mesh) {
        delete m_mesh;
    }
}

void PowerUp::update(float dt) {
    if (m_collected) return;
    m_rotation += dt * 4.2f;
    m_bobOffset = std::sin(m_rotation * 1.8f) * 0.18f;
}

bool PowerUp::checkCollision(const AABB& playerBox) const {
    if (m_collected) return false;

    AABB box;
    box.min = m_currentPos + glm::vec3(-0.55f, -0.55f + m_bobOffset, -0.55f);
    box.max = m_currentPos + glm::vec3(0.55f, 0.55f + m_bobOffset, 0.55f);

    return playerBox.intersects(box);
}

void PowerUp::render(const Shader& shader) const {
    if (m_collected || !m_mesh) return;

    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(m_currentPos.x, m_currentPos.y + m_bobOffset, m_currentPos.z));
    model = glm::rotate(model, m_rotation, glm::vec3(0.0f, 1.0f, 0.0f));

    shader.setMat4("u_Model", model);
    m_mesh->draw();
}
