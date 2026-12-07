#ifndef HUD_H
#define HUD_H

#include "../Entities/Villain.h"
#include "../Worlds/World.h"
#include "../Worlds/WorldManager.h"
#include <string>

class HUD {
public:
    HUD();
    ~HUD();

    void update(float dt);
    void render(int score, int distance, int collectibles, int multiplier, int lives,
                const Villain& villain, const DisneyWorldDef& world,
                int activePowerUpType, float activePowerUpDuration,
                const ObstacleAlert& alert,
                float storyProgress, bool isTransitioning, const std::string& transitionMsg,
                bool hasWarningBanner, const std::string& warningMsg, const glm::vec4& warningColor,
                bool isMuted, bool showDebug) const;

private:
    float m_animPulse;
};

#endif // HUD_H
