#include "Villain.h"
#include "../Engine/OrganicMesh.h"
#include "../Engine/AudioManager.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <algorithm>

// Visible chase distances (placed directly in front of the camera eye so the villain is ALWAYS clearly seen pursuing)
const float SAFE_DISTANCE = 4.6f;
const float WARNING_DISTANCE = 3.2f;
const float CRITICAL_DISTANCE = 1.9f;
const float CAUGHT_DISTANCE = 0.75f;

Villain::Villain()
    : m_villainIndex(0),
      m_villainMesh(nullptr),
      m_position(0.0f, 0.0f, SAFE_DISTANCE),
      m_laneX(0.0f),
      m_chaseDistance(SAFE_DISTANCE),
      m_maxDistance(5.6f),
      m_reachAnimationTime(0.0f),
      m_strideCycle(0.0f),
      m_currentTier(VillainTier::Safe),
      m_lastTier(VillainTier::Safe)
{
}

Villain::~Villain() {
    if (m_villainMesh) {
        delete m_villainMesh;
    }
}

void Villain::init(int villainIndex) {
    m_villainIndex = villainIndex;
    loadVillainMesh();
    reset();
}

void Villain::setVillain(int index) {
    m_villainIndex = index;
    loadVillainMesh();
}

void Villain::loadVillainMesh() {
    if (m_villainMesh) {
        delete m_villainMesh;
        m_villainMesh = nullptr;
    }

    switch (m_villainIndex) {
        case 0: m_villainMesh = OrganicMesh::createLadyTremaineMesh(); break;
        case 1: m_villainMesh = OrganicMesh::createEvilQueenMesh(); break;
        case 2: m_villainMesh = OrganicMesh::createJafarMesh(); break;
        case 3: m_villainMesh = OrganicMesh::createMotherGothelMesh(); break;
        case 4: m_villainMesh = OrganicMesh::createScarMesh(); break;
        case 5: m_villainMesh = OrganicMesh::createUrsulaMesh(); break;
        case 6: m_villainMesh = OrganicMesh::createCaptainHookMesh(); break;
        case 7: m_villainMesh = OrganicMesh::createPrinceHansMesh(); break;
        default: m_villainMesh = OrganicMesh::createLadyTremaineMesh(); break;
    }
}

void Villain::reset() {
    m_chaseDistance = SAFE_DISTANCE;
    m_laneX = 0.0f;
    m_position = glm::vec3(0.0f, 0.0f, SAFE_DISTANCE);
    m_reachAnimationTime = 0.0f;
    m_strideCycle = 0.0f;
    m_currentTier = VillainTier::Safe;
    m_lastTier = VillainTier::Safe;
}

void Villain::surgeForward(float penaltyDistance) {
    m_chaseDistance = std::max(2.0f, m_chaseDistance - penaltyDistance);
    updateTier();
}

void Villain::forceCatch() {
    m_chaseDistance = CAUGHT_DISTANCE - 0.2f;
    m_currentTier = VillainTier::Caught;
}

void Villain::update(float dt, const glm::vec3& playerPos, bool playerStumbled) {
    m_reachAnimationTime += dt * 3.5f;
    m_strideCycle += dt * 9.5f;

    // Longitudinal separation dynamics:
    // If player stumbled, villain rapidly surges forward
    if (playerStumbled) {
        surgeForward(1.35f);
    } else {
        // Player gradually pulls away when running cleanly
        m_chaseDistance = std::min(m_maxDistance, m_chaseDistance + dt * 0.45f);
    }

    updateTier();

    // Lateral pursuit: smoothly tracks player's lateral coordinate with realistic inertia
    float dx = playerPos.x - m_laneX;
    m_laneX += dx * std::min(1.0f, dt * 5.2f);

    // Flanking shoulder offset (+-0.85m) ensures villain is clearly visible on screen beside/behind player
    float shoulderOffset = (m_laneX >= 0.0f) ? -0.85f : 0.85f;
    m_position.x = m_laneX + shoulderOffset;
    m_position.y = 0.0f;
    m_position.z = playerPos.z + m_chaseDistance;
}

void Villain::updateTier() {
    m_lastTier = m_currentTier;

    if (m_chaseDistance <= CAUGHT_DISTANCE) {
        m_currentTier = VillainTier::Caught;
    } else if (m_chaseDistance <= CRITICAL_DISTANCE) {
        m_currentTier = VillainTier::Critical;
    } else if (m_chaseDistance <= WARNING_DISTANCE) {
        m_currentTier = VillainTier::Warning;
    } else {
        m_currentTier = VillainTier::Safe;
    }

    // Play warning sound when crossing into warning or critical tier
    if (m_currentTier != m_lastTier) {
        if (m_currentTier == VillainTier::Warning || m_currentTier == VillainTier::Critical) {
            AudioManager::getInstance().playSound(SoundEffect::Warning);
        }
    }
}

void Villain::render(const Shader& shader) const {
    if (!m_villainMesh) return;

    glm::mat4 model(1.0f);
    // 1. World Translation
    float strideBounce = std::abs(std::sin(m_strideCycle)) * 0.12f;
    model = glm::translate(model, glm::vec3(m_position.x, m_position.y + strideBounce, m_position.z));

    // 2. Villain faces directly forward towards the hero/heroine!
    // (Mesh was built facing -Z towards the hero; DO NOT rotate 180 towards screen!)

    // 3. Menacing predatory forward pursuit lean (towards -Z, reaching for the hero!)
    float pursuitLean = glm::radians(-12.0f);
    if (m_currentTier == VillainTier::Critical || m_currentTier == VillainTier::Caught) {
        pursuitLean = glm::radians(-24.0f); // Aggressive lunging forward lean
    }
    model = glm::rotate(model, pursuitLean, glm::vec3(1.0f, 0.0f, 0.0f));

    // 4. Torso twist during predatory sprint
    float strideTwist = std::sin(m_strideCycle) * glm::radians(6.5f);
    model = glm::rotate(model, strideTwist, glm::vec3(0.0f, 1.0f, 0.0f));

    // 5. Subtle lateral sway
    float sway = std::cos(m_strideCycle) * glm::radians(3.5f);
    model = glm::rotate(model, sway, glm::vec3(0.0f, 0.0f, 1.0f));

    // 6. Imposing Villain Scale
    model = glm::scale(model, glm::vec3(1.25f));

    shader.setMat4("u_Model", model);
    m_villainMesh->draw();
}
