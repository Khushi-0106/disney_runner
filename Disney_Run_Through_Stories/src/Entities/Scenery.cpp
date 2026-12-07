#include "Scenery.h"
#include "../Engine/OrganicMesh.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cstdlib>
#include <algorithm>

SceneryManager::SceneryManager()
    : m_worldIndex(0), m_towerMesh(nullptr), m_treeMesh(nullptr), m_spireMesh(nullptr)
{
}

SceneryManager::~SceneryManager() {
    if (m_towerMesh) delete m_towerMesh;
    if (m_treeMesh) delete m_treeMesh;
    if (m_spireMesh) delete m_spireMesh;
}

void SceneryManager::init(int worldIndex) {
    m_worldIndex = worldIndex;

    if (m_towerMesh) { delete m_towerMesh; m_towerMesh = nullptr; }
    if (m_treeMesh) { delete m_treeMesh; m_treeMesh = nullptr; }
    if (m_spireMesh) { delete m_spireMesh; m_spireMesh = nullptr; }

    glm::vec4 stone(0.72f, 0.72f, 0.75f, 1.0f);
    glm::vec4 roof(0.25f, 0.45f, 0.85f, 1.0f);

    if (m_worldIndex == 2) { // Aladdin
        stone = glm::vec4(0.92f, 0.78f, 0.55f, 1.0f);
        roof = glm::vec4(0.95f, 0.82f, 0.20f, 1.0f);
    } else if (m_worldIndex == 3) { // Tangled
        stone = glm::vec4(0.68f, 0.62f, 0.55f, 1.0f);
        roof = glm::vec4(0.55f, 0.25f, 0.35f, 1.0f);
    }

    m_towerMesh = OrganicMesh::createCastleTowerMesh(stone, roof);
    m_treeMesh = OrganicMesh::createEnchantedTreeMesh();
    m_spireMesh = OrganicMesh::createIceSpireMesh();

    reset();
}

void SceneryManager::reset() {
    m_items.clear();
    // Pre-populate scenery along the first 250 meters
    spawnChunk(10.0f, -250.0f);
}

void SceneryManager::spawnChunk(float startZ, float endZ) {
    for (float z = startZ; z > endZ; z -= 18.0f) {
        // Left side scenery
        SceneryItem leftItem;
        leftItem.position = glm::vec3(-7.5f - (float)(rand() % 4), 0.0f, z);
        leftItem.scale = 0.85f + (float)(rand() % 40) / 100.0f;
        leftItem.rotation = (float)(rand() % 360);
        leftItem.type = rand() % 3;
        m_items.push_back(leftItem);

        // Right side scenery
        SceneryItem rightItem;
        rightItem.position = glm::vec3(7.5f + (float)(rand() % 4), 0.0f, z - 9.0f);
        rightItem.scale = 0.85f + (float)(rand() % 40) / 100.0f;
        rightItem.rotation = (float)(rand() % 360);
        rightItem.type = rand() % 3;
        m_items.push_back(rightItem);
    }
}

void SceneryManager::update(float playerZ) {
    // Remove scenery behind player and generate new ahead
    m_items.erase(std::remove_if(m_items.begin(), m_items.end(), [playerZ](const SceneryItem& item) {
        return item.position.z > playerZ + 25.0f;
    }), m_items.end());

    float minZ = playerZ;
    for (const auto& item : m_items) {
        if (item.position.z < minZ) minZ = item.position.z;
    }

    if (minZ > playerZ - 180.0f) {
        spawnChunk(minZ, minZ - 80.0f);
    }
}

void SceneryManager::render(const Shader& shader) const {
    for (const auto& item : m_items) {
        glm::mat4 model(1.0f);
        model = glm::translate(model, item.position);
        model = glm::rotate(model, glm::radians(item.rotation), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(item.scale));

        shader.setMat4("u_Model", model);

        if (m_worldIndex == 7 && m_spireMesh) { // Frozen
            m_spireMesh->draw();
        } else if (m_worldIndex == 1 || m_worldIndex == 4) { // Snow White / Lion King
            if (m_treeMesh) m_treeMesh->draw();
        } else {
            if (item.type == 0 && m_towerMesh) {
                m_towerMesh->draw();
            } else if (m_treeMesh) {
                m_treeMesh->draw();
            }
        }
    }
}
