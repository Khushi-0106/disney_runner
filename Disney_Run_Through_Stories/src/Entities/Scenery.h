#ifndef SCENERY_H
#define SCENERY_H

#include "../Engine/Mesh.h"
#include "../Engine/Shader.h"
#include <glm/glm.hpp>
#include <vector>

struct SceneryItem {
    glm::vec3 position;
    float scale;
    float rotation;
    int type;
};

class SceneryManager {
public:
    SceneryManager();
    ~SceneryManager();

    void init(int worldIndex);
    void reset();
    void update(float playerZ);
    void render(const Shader& shader) const;

private:
    int m_worldIndex;
    std::vector<SceneryItem> m_items;
    Mesh* m_towerMesh;
    Mesh* m_treeMesh;
    Mesh* m_spireMesh;

    void spawnChunk(float startZ, float endZ);
};

#endif // SCENERY_H
