#ifndef WORLD_MANAGER_H
#define WORLD_MANAGER_H

#include "World.h"
#include "../Engine/Mesh.h"
#include "../Engine/Shader.h"
#include "../Entities/Obstacle.h"
#include "../Entities/Collectible.h"
#include "../Entities/PowerUp.h"
#include "../Entities/Scenery.h"
#include "../Player/Player.h"
#include <vector>
#include <memory>

class Villain;

struct ObstacleAlert {
    bool hasAlert;
    ObstacleCategory category;
    int lane;
    float distance;
    int safeLane; // Recommended lane for full blockers (-1, 0, or 1)
};

class WorldManager {
public:
    WorldManager();
    ~WorldManager();

    void init(int initialWorldIndex = 0);
    void reset();
    void setWorld(int worldIndex, bool fullReset = true);
    void update(float dt, Player& player);
    void renderRoad(const Shader& shader) const;
    void renderEntities(const Shader& shader) const;

    // Upcoming Obstacle Proactive Warning System
    ObstacleAlert getUpcomingObstacleAlert(float playerZ, int playerLane) const;

    // Dynamic Story World Progression (changes worlds every 100 points in order)
    bool checkStoryProgression(int currentScore, float runTime);
    void advanceToNextWorld(Player& player, Villain& villain);
    float getStoryProgressionRatio(int currentScore) const;
    bool isTransitioning() const { return m_transitionTimer > 0.0f; }
    std::string getTransitionMessage() const { return m_transitionMessage; }

    // Graze Warning & Heart Save HUD feedback
    bool hasWarningBanner() const { return m_warningBannerTimer > 0.0f; }
    std::string getWarningBannerMessage() const { return m_warningBannerMsg; }
    glm::vec4 getWarningBannerColor() const { return m_warningBannerColor; }

    const DisneyWorldDef& getCurrentWorld() const { return m_worlds[m_currentWorldIndex]; }
    const std::vector<DisneyWorldDef>& getAllWorlds() const { return m_worlds; }
    int getCurrentWorldIndex() const { return m_currentWorldIndex; }
    WorldLighting getCurrentLighting() const;

    int getCollectedCount() const { return m_collectedCount; }
    int getCoinsInCurrentWorld() const { return m_coinsInCurrentWorld; }
    float getActivePowerUpDuration() const { return m_activePowerUpDuration; }
    int getActivePowerUpType() const { return m_activePowerUpType; }

private:
    int m_currentWorldIndex;
    std::vector<DisneyWorldDef> m_worlds;
    WorldLighting m_previousLighting;

    Mesh* m_roadMesh;
    std::vector<float> m_roadSegmentZ;

    std::vector<std::unique_ptr<Obstacle>> m_obstacles;
    std::vector<std::unique_ptr<Collectible>> m_collectibles;
    std::vector<std::unique_ptr<PowerUp>> m_powerUps;
    SceneryManager m_sceneryManager;

    float m_nextSpawnZ;
    int m_collectedCount;
    int m_coinsInCurrentWorld; // Tracks 200 coins per world goal

    // Active power-up
    int m_activePowerUpType; // -1 = None, 0 = Shield, 1 = Carpet Dash, 2 = 2x Multiplier, 3 = Magnet
    float m_activePowerUpDuration;

    // Story progression & chapter transitions
    int m_scoreAtLastTransition;
    float m_timeAtLastTransition;
    float m_transitionTimer;
    std::string m_transitionMessage;

    // Obstacle graze / heart save banner
    float m_warningBannerTimer;
    std::string m_warningBannerMsg;
    glm::vec4 m_warningBannerColor;

    void initWorldDefinitions();
    void updateRoad(float playerZ);
    void spawnPatterns(float playerZ);
};

#endif // WORLD_MANAGER_H
