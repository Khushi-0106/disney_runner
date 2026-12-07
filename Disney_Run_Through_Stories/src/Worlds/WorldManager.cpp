#include "WorldManager.h"
#include "../Engine/OrganicMesh.h"
#include "../Engine/AudioManager.h"
#include "../Entities/Villain.h"
#include "../Score/ScoreManager.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cstdlib>
#include <algorithm>

const float ROAD_SEGMENT_LENGTH = 40.0f;
const float ROAD_WIDTH = 8.5f;

WorldManager::WorldManager()
    : m_currentWorldIndex(0),
      m_roadMesh(nullptr),
      m_nextSpawnZ(-25.0f),
      m_collectedCount(0),
      m_coinsInCurrentWorld(0),
      m_activePowerUpType(-1),
      m_activePowerUpDuration(0.0f),
      m_scoreAtLastTransition(0),
      m_timeAtLastTransition(0.0f),
      m_transitionTimer(0.0f),
      m_transitionMessage(""),
      m_warningBannerTimer(0.0f),
      m_warningBannerMsg(""),
      m_warningBannerColor(1.0f, 0.8f, 0.2f, 1.0f)
{
    initWorldDefinitions();
}

WorldManager::~WorldManager() {
    if (m_roadMesh) {
        delete m_roadMesh;
    }
}

void WorldManager::initWorldDefinitions() {
    m_worlds.resize(8);

    // 0: Cinderella
    m_worlds[0] = {
        0, "Cinderella's Royal Palace", "Cinderella", "Lady Tremaine",
        "Fairy Godmother's Magic Shield", "Glass Slipper",
        "Run through the grand palace ballrooms and enchanted royal courtyards.",
        "A dream is a wish your heart makes!",
        "You shall NOT go to the royal ball!",
        "Race to the pumpkin carriage before the clock strikes twelve!",
        glm::vec4(0.85f, 0.88f, 0.95f, 1.0f), glm::vec4(0.92f, 0.78f, 0.25f, 1.0f),
        WorldLighting::getPreset(DisneyWorldId::Cinderella)
    };

    // 1: Snow White
    m_worlds[1] = {
        1, "Snow White's Enchanted Forest", "Snow White", "Evil Queen",
        "Enchanted Forest Protection", "Ruby Apple",
        "Leap over mossy woodland logs and dark thickets near the Seven Dwarfs' cottage.",
        "Whistle while you work!",
        "Magic Mirror on the wall, who is the fairest of them all?",
        "Escape through the dark woods to the Dwarfs' cottage!",
        glm::vec4(0.38f, 0.28f, 0.18f, 1.0f), glm::vec4(0.18f, 0.55f, 0.22f, 1.0f),
        WorldLighting::getPreset(DisneyWorldId::SnowWhite)
    };

    // 2: Aladdin
    m_worlds[2] = {
        2, "Agrabah Desert Streets", "Aladdin", "Jafar",
        "Magic Carpet Dash", "Magic Lamp",
        "Sprint across sun-drenched rooftops, bustling bazaars, and palace terraces.",
        "A whole new world awaits!",
        "Your time is up street rat! The lamp is MINE!",
        "Outrun Jafar's guards and soar above the bazaar rooftops!",
        glm::vec4(0.88f, 0.75f, 0.55f, 1.0f), glm::vec4(0.75f, 0.25f, 0.18f, 1.0f),
        WorldLighting::getPreset(DisneyWorldId::Aladdin)
    };

    // 3: Tangled
    m_worlds[3] = {
        3, "Kingdom of Corona", "Rapunzel", "Mother Gothel",
        "Golden Hair Radiance", "Sun Crest Lantern",
        "Dash along cobblestone kingdom streets beneath thousands of floating festival lanterns.",
        "At last I see the light!",
        "Mother knows best! Stay inside the tower!",
        "Follow the thousands of glowing floating lanterns to the palace!",
        glm::vec4(0.72f, 0.65f, 0.60f, 1.0f), glm::vec4(0.68f, 0.35f, 0.65f, 1.0f),
        WorldLighting::getPreset(DisneyWorldId::Tangled)
    };

    // 4: The Lion King
    m_worlds[4] = {
        4, "Pride Lands of Africa", "Simba", "Scar",
        "Roar of the Elders", "Golden Sun Emblem",
        "Leap across golden savannah plateaus, acacia tree ridges, and Pride Rock cliffs.",
        "Remember who you are!",
        "Long live the King! Run away and NEVER return!",
        "Leap across the gorge to reclaim your place in the Circle of Life!",
        glm::vec4(0.82f, 0.62f, 0.35f, 1.0f), glm::vec4(0.92f, 0.45f, 0.18f, 1.0f),
        WorldLighting::getPreset(DisneyWorldId::LionKing)
    };

    // 5: The Little Mermaid
    m_worlds[5] = {
        5, "Atlantica Underwater Realm", "Ariel", "Ursula",
        "Mermaid Dolphin Dash", "Golden Trident",
        "Glide above shimmering bioluminescent coral reefs and ancient sunken palace arches.",
        "Part of your world!",
        "Poor unfortunate souls! The ocean belongs to ME!",
        "Outrace Ursula's dark whirlpool tentacles to reach the surface!",
        glm::vec4(0.18f, 0.45f, 0.65f, 1.0f), glm::vec4(0.22f, 0.85f, 0.78f, 1.0f),
        WorldLighting::getPreset(DisneyWorldId::LittleMermaid)
    };

    // 6: Peter Pan
    m_worlds[6] = {
        6, "Neverland Pirate Cove", "Peter Pan", "Captain Hook",
        "Pixie Dust Flight", "Pixie Dust Bottle",
        "Navigate the deck planks of the Jolly Roger and misty Neverland lagoons.",
        "All you need is faith, trust and pixie dust!",
        "Blast that Peter Pan! I will have you for codfish!",
        "Fly across the Jolly Roger ship deck and avoid Hook's steel hook!",
        glm::vec4(0.45f, 0.32f, 0.22f, 1.0f), glm::vec4(0.85f, 0.18f, 0.22f, 1.0f),
        WorldLighting::getPreset(DisneyWorldId::PeterPan)
    };

    // 7: Frozen
    m_worlds[7] = {
        7, "Arendelle Frozen Fjord", "Elsa", "Prince Hans",
        "Ice Frost Barrier", "Ice Crystal",
        "Sprint across glistening crystalline ice bridges leading to the Elsa Ice Palace.",
        "The cold never bothered me anyway!",
        "There is no escaping the winter storm!",
        "Cast ice frost bridges across the fjord to reach the North Mountain!",
        glm::vec4(0.78f, 0.90f, 0.98f, 1.0f), glm::vec4(0.40f, 0.70f, 0.95f, 1.0f),
        WorldLighting::getPreset(DisneyWorldId::Frozen)
    };
}

void WorldManager::init(int initialWorldIndex) {
    setWorld(initialWorldIndex);
}

void WorldManager::setWorld(int worldIndex, bool fullReset) {
    if (worldIndex < 0 || worldIndex >= (int)m_worlds.size()) {
        worldIndex = 0;
    }
    m_currentWorldIndex = worldIndex;

    if (m_roadMesh) {
        delete m_roadMesh;
        m_roadMesh = nullptr;
    }

    const auto& w = m_worlds[m_currentWorldIndex];
    m_roadMesh = OrganicMesh::createRoadSegmentMesh(ROAD_SEGMENT_LENGTH, ROAD_WIDTH, w.roadColor, w.borderColor);

    m_sceneryManager.init(m_currentWorldIndex);
    if (fullReset) {
        reset();
    }
}

void WorldManager::reset() {
    m_roadSegmentZ.clear();
    for (int i = 0; i < 7; ++i) {
        m_roadSegmentZ.push_back(-i * ROAD_SEGMENT_LENGTH);
    }

    m_obstacles.clear();
    m_collectibles.clear();
    m_powerUps.clear();

    m_nextSpawnZ = -30.0f;
    m_collectedCount = 0;
    m_coinsInCurrentWorld = 0;
    m_activePowerUpType = -1;
    m_activePowerUpDuration = 0.0f;

    // Spawn an early Extra Heart Life so players can see and collect it early!
    m_powerUps.push_back(std::make_unique<PowerUp>(PowerUpType::Heart, 0, -45.0f));

    m_scoreAtLastTransition = 0;
    m_timeAtLastTransition = 0.0f;
    m_transitionTimer = 0.0f;
    m_transitionMessage = "";
    m_warningBannerTimer = 0.0f;
    m_warningBannerMsg = "";

    m_sceneryManager.reset();
}

void WorldManager::updateRoad(float playerZ) {
    for (size_t i = 0; i < m_roadSegmentZ.size(); ++i) {
        if (m_roadSegmentZ[i] > playerZ + ROAD_SEGMENT_LENGTH) {
            // Find furthest segment
            float minZ = 0.0f;
            for (float z : m_roadSegmentZ) {
                if (z < minZ) minZ = z;
            }
            m_roadSegmentZ[i] = minZ - ROAD_SEGMENT_LENGTH;
        }
    }
}

void WorldManager::spawnPatterns(float playerZ) {
    while (m_nextSpawnZ > playerZ - 140.0f) {
        int pattern = rand() % 5;
        int safeLane = (rand() % 3) - 1;

        if (pattern == 0) { // Single Low Hurdle + Collectibles above
            int lane = (rand() % 3) - 1;
            m_obstacles.push_back(std::make_unique<Obstacle>(ObstacleCategory::LowHurdle, lane, m_nextSpawnZ, m_currentWorldIndex));
            // Jump reward collectible above hurdle
            m_collectibles.push_back(std::make_unique<Collectible>(lane, m_nextSpawnZ, m_currentWorldIndex));
        } else if (pattern == 1) { // Overhead Barrier (must slide)
            int lane = (rand() % 3) - 1;
            m_obstacles.push_back(std::make_unique<Obstacle>(ObstacleCategory::Overhead, lane, m_nextSpawnZ, m_currentWorldIndex));
        } else if (pattern == 2) { // Double Blocker (forces lane switch to safeLane)
            for (int l = -1; l <= 1; ++l) {
                if (l != safeLane) {
                    m_obstacles.push_back(std::make_unique<Obstacle>(ObstacleCategory::FullBlocker, l, m_nextSpawnZ, m_currentWorldIndex));
                }
            }
            // Collectible trail guiding into the safe lane
            m_collectibles.push_back(std::make_unique<Collectible>(safeLane, m_nextSpawnZ, m_currentWorldIndex));
        } else if (pattern == 3) { // Collectible chain across a lane
            int lane = (rand() % 3) - 1;
            for (int k = 0; k < 3; ++k) {
                m_collectibles.push_back(std::make_unique<Collectible>(lane, m_nextSpawnZ - k * 3.5f, m_currentWorldIndex));
            }
        } else { // Power-Up or Extra Heart Life spawn!
            int pType = rand() % 5; // 0=Shield, 1=Carpet, 2=2x, 3=Magnet, 4=Heart Extra Life
            int lane = (rand() % 3) - 1;
            m_powerUps.push_back(std::make_unique<PowerUp>(static_cast<PowerUpType>(pType), lane, m_nextSpawnZ));
        }

        m_nextSpawnZ -= 22.0f + (rand() % 12);
    }
}

void WorldManager::update(float dt, Player& player) {
    float playerZ = player.getPosition().z;
    updateRoad(playerZ);
    spawnPatterns(playerZ);
    m_sceneryManager.update(playerZ);

    if (m_transitionTimer > 0.0f) {
        m_transitionTimer -= dt;
    }
    if (m_warningBannerTimer > 0.0f) {
        m_warningBannerTimer -= dt;
    }
    m_timeAtLastTransition += dt;

    // Active power-up timer
    if (m_activePowerUpDuration > 0.0f) {
        m_activePowerUpDuration -= dt;
        if (m_activePowerUpDuration <= 0.0f) {
            m_activePowerUpType = -1;
            player.setShield(false);
            player.setCarpetDash(false);
        }
    }

    bool magnetActive = (m_activePowerUpType == 3);
    AABB playerBox = player.getBoundingBox();

    // 1. Check Obstacle collisions (Slight Touch Warning vs Complete Crash)
    for (auto& obs : m_obstacles) {
        obs->update(dt);
        if (!obs->isPassed() && obs->getZ() > playerZ - 1.5f && obs->getZ() < playerZ + 1.5f) {
            AABB obsBox = obs->getBoundingBox();
            if (playerBox.intersects(obsBox)) {
                obs->markPassed();
                if (player.hasCarpetDash()) {
                    // Smashes cleanly through obstacles during Carpet Dash!
                    AudioManager::getInstance().playSound(SoundEffect::ShieldHit);
                } else if (!player.isInvulnerable()) {
                    float overlapX = std::min(playerBox.max.x, obsBox.max.x) - std::max(playerBox.min.x, obsBox.min.x);
                    float overlapY = std::min(playerBox.max.y, obsBox.max.y) - std::max(playerBox.min.y, obsBox.min.y);

                    // Slight touch / graze on edge -> Warning only!
                    bool isSlightTouch = (overlapX < 0.34f || overlapY < 0.26f) &&
                                         (obs->getCategory() != ObstacleCategory::FullBlocker || overlapX < 0.28f);

                    if (isSlightTouch) {
                        player.takeDamage(1);
                        m_warningBannerTimer = 1.8f;
                        m_warningBannerMsg = "OBSTACLE GRAZE WARNING! WATCH OUT!";
                        m_warningBannerColor = glm::vec4(1.0f, 0.78f, 0.12f, 1.0f);
                    } else {
                        // Complete crash! Uses Shield or Extra Heart Life if available, else Game Over!
                        int livesBefore = player.getLives();
                        bool hadShield = player.hasShield();
                        player.takeDamage(3);

                        if (hadShield) {
                            m_warningBannerTimer = 1.8f;
                            m_warningBannerMsg = "MAGIC SHIELD ABSORBED THE CRASH!";
                            m_warningBannerColor = glm::vec4(0.30f, 0.85f, 1.0f, 1.0f);
                        } else if (livesBefore > 0 && player.getLives() < livesBefore) {
                            m_warningBannerTimer = 2.2f;
                            m_warningBannerMsg = "HEART SAVED YOU! (" + std::to_string(player.getLives()) + " LIVES LEFT)";
                            m_warningBannerColor = glm::vec4(1.0f, 0.30f, 0.45f, 1.0f);
                        }
                    }
                }
            }
        }
    }

    // 2. Check Collectibles
    for (auto& col : m_collectibles) {
        col->update(dt, player.getPosition(), magnetActive);
        if (!col->isCollected() && col->checkCollision(playerBox)) {
            col->collect();
            m_collectedCount++;
            m_coinsInCurrentWorld++;
            ScoreManager::getInstance().addCollectiblePoints(1);
            AudioManager::getInstance().playSound(SoundEffect::Coin);
        }
    }

    // 3. Check PowerUps & Heart Extra Lives
    for (auto& pu : m_powerUps) {
        pu->update(dt);
        if (!pu->isCollected() && pu->checkCollision(playerBox)) {
            pu->collect();
            if (pu->getType() == PowerUpType::Heart) {
                player.addLife();
                player.activatePowerUp();
                m_warningBannerTimer = 2.0f;
                m_warningBannerMsg = "+1 EXTRA HEART LIFE! (" + std::to_string(player.getLives()) + " LIVES)";
                m_warningBannerColor = glm::vec4(1.0f, 0.25f, 0.45f, 1.0f);
            } else {
                m_activePowerUpType = static_cast<int>(pu->getType());
                m_activePowerUpDuration = 9.0f; // 9 seconds duration
                player.activatePowerUp();

                if (pu->getType() == PowerUpType::Shield) {
                    player.setShield(true);
                } else if (pu->getType() == PowerUpType::CarpetDash) {
                    player.setCarpetDash(true);
                }
            }
        }
    }

    // Clean up passed entities far behind player
    m_obstacles.erase(std::remove_if(m_obstacles.begin(), m_obstacles.end(), [playerZ](const std::unique_ptr<Obstacle>& o) {
        return o->getZ() > playerZ + 25.0f;
    }), m_obstacles.end());

    m_collectibles.erase(std::remove_if(m_collectibles.begin(), m_collectibles.end(), [playerZ](const std::unique_ptr<Collectible>& c) {
        return c->getZ() > playerZ + 25.0f || c->isCollected();
    }), m_collectibles.end());

    m_powerUps.erase(std::remove_if(m_powerUps.begin(), m_powerUps.end(), [playerZ](const std::unique_ptr<PowerUp>& p) {
        return p->getZ() > playerZ + 25.0f || p->isCollected();
    }), m_powerUps.end());
}

void WorldManager::renderRoad(const Shader& shader) const {
    if (!m_roadMesh) return;
    for (float z : m_roadSegmentZ) {
        glm::mat4 model(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, z));
        shader.setMat4("u_Model", model);
        m_roadMesh->draw();
    }
}

void WorldManager::renderEntities(const Shader& shader) const {
    m_sceneryManager.render(shader);

    for (const auto& obs : m_obstacles) {
        obs->render(shader);
    }
    for (const auto& col : m_collectibles) {
        col->render(shader);
    }
    for (const auto& pu : m_powerUps) {
        pu->render(shader);
    }
}

ObstacleAlert WorldManager::getUpcomingObstacleAlert(float playerZ, int playerLane) const {
    ObstacleAlert alert;
    alert.hasAlert = false;
    alert.category = ObstacleCategory::LowHurdle;
    alert.lane = playerLane;
    alert.distance = 999.0f;
    alert.safeLane = 0;

    float closestZ = -99999.0f;
    const Obstacle* closestObs = nullptr;

    for (const auto& obs : m_obstacles) {
        if (!obs->isPassed()) {
            float z = obs->getZ();
            if (z < playerZ && z > playerZ - 36.0f) {
                if (obs->getLane() == playerLane) {
                    if (z > closestZ) {
                        closestZ = z;
                        closestObs = obs.get();
                    }
                }
            }
        }
    }

    if (closestObs) {
        alert.hasAlert = true;
        alert.category = closestObs->getCategory();
        alert.lane = closestObs->getLane();
        alert.distance = playerZ - closestObs->getZ();

        if (alert.category == ObstacleCategory::FullBlocker) {
            bool leftBlocked = false;
            bool rightBlocked = false;
            bool centerBlocked = false;

            for (const auto& o : m_obstacles) {
                if (std::abs(o->getZ() - closestObs->getZ()) < 2.0f) {
                    if (o->getLane() == -1) leftBlocked = true;
                    if (o->getLane() == 0) centerBlocked = true;
                    if (o->getLane() == 1) rightBlocked = true;
                }
            }

            if (playerLane == 0) {
                alert.safeLane = (!leftBlocked) ? -1 : ((!rightBlocked) ? 1 : 0);
            } else if (playerLane == -1) {
                alert.safeLane = (!centerBlocked) ? 0 : 1;
            } else {
                alert.safeLane = (!centerBlocked) ? 0 : -1;
            }
        }
    }
    return alert;
}

bool WorldManager::checkStoryProgression(int currentScore, float runTime) {
    if (m_transitionTimer > 0.0f) return false;

    // Advance to the next Disney world strictly every 100 points gained in the current world!
    // (Fixed: removed the buggy runTime - m_timeAtLastTransition check that caused 1s rapid switching)
    (void)runTime;
    return (currentScore - m_scoreAtLastTransition >= 100);
}

void WorldManager::advanceToNextWorld(Player& player, Villain& villain) {
    m_previousLighting = getCurrentWorld().lighting;
    int nextWorld = (m_currentWorldIndex + 1) % 8;
    setWorld(nextWorld, false); // Seamless transition: keep road streaming
    player.setCharacter(nextWorld);
    player.triggerCelebrationSpin();
    villain.setVillain(nextWorld);

    m_scoreAtLastTransition = ScoreManager::getInstance().getCurrentScore();
    m_coinsInCurrentWorld = 0;
    m_timeAtLastTransition = 0.0f;
    m_transitionTimer = 4.2f;
    m_transitionMessage = "CHAPTER COMPLETED! NOW ENTERING: " + getCurrentWorld().title;

    AudioManager::getInstance().playSound(SoundEffect::Victory);
    AudioManager::getInstance().playWorldVoice(nextWorld); // Play welcome narration!
}

WorldLighting WorldManager::getCurrentLighting() const {
    const auto& target = getCurrentWorld().lighting;
    if (m_transitionTimer <= 0.0f) {
        return target;
    }
    // Smooth cosine transition over 4.2s
    float factor = 1.0f - (m_transitionTimer / 4.2f);
    factor = std::clamp(factor, 0.0f, 1.0f);
    float smoothT = 0.5f - 0.5f * std::cos(factor * 3.14159265f);

    WorldLighting blended = target;
    blended.skyTopColor = glm::mix(m_previousLighting.skyTopColor, target.skyTopColor, smoothT);
    blended.skyBottomColor = glm::mix(m_previousLighting.skyBottomColor, target.skyBottomColor, smoothT);
    blended.fogColor = glm::mix(m_previousLighting.fogColor, target.fogColor, smoothT);
    blended.ambientColor = glm::mix(m_previousLighting.ambientColor, target.ambientColor, smoothT);
    blended.dirLightColor = glm::mix(m_previousLighting.dirLightColor, target.dirLightColor, smoothT);
    blended.fogNear = glm::mix(m_previousLighting.fogNear, target.fogNear, smoothT);
    blended.fogFar = glm::mix(m_previousLighting.fogFar, target.fogFar, smoothT);
    return blended;
}

float WorldManager::getStoryProgressionRatio(int currentScore) const {
    float scoreRatio = (float)(currentScore - m_scoreAtLastTransition) / 100.0f;
    return std::clamp(scoreRatio, 0.0f, 1.0f);
}
