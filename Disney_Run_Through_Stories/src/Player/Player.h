#ifndef PLAYER_H
#define PLAYER_H

#include "../Engine/Mesh.h"
#include "../Engine/Shader.h"
#include <glm/glm.hpp>
#include <string>

enum class AnimationState {
    Idle,
    Running,
    JumpAnticipation,
    Jumping,
    Falling,
    Landing,
    Sliding,
    Dodging,
    Stumbling,
    HitReaction,
    CollectibleReaction,
    PowerUpActivation,
    Victory,
    Defeat
};

struct AABB {
    glm::vec3 min;
    glm::vec3 max;

    bool intersects(const AABB& o) const {
        return (min.x <= o.max.x && max.x >= o.min.x) &&
               (min.y <= o.max.y && max.y >= o.min.y) &&
               (min.z <= o.max.z && max.z >= o.min.z);
    }
};

class Player {
public:
    Player();
    ~Player();

    void init(int characterIndex);
    void reset();
    void update(float dt);
    void render(const Shader& shader) const;

    // Actions
    void moveLeft();
    void moveRight();
    void jump();
    void slide();
    void takeDamage(int tier); // 1 = Slight Touch/Graze (warning), 2 = Medium Crash, 3 = Complete Crash
    void activatePowerUp();
    void triggerVictory();
    void triggerCelebrationSpin();

    // Lives (Extra Heart Lives)
    int getLives() const { return m_lives; }
    void addLife() { m_lives++; }
    bool consumeLife() {
        if (m_lives > 0) {
            m_lives--;
            return true;
        }
        return false;
    }

    // State queries
    int getCurrentLane() const { return m_targetLane; }
    glm::vec3 getPosition() const { return m_position; }
    AABB getBoundingBox() const;
    AnimationState getAnimationState() const { return m_animState; }
    bool isInvulnerable() const { return m_invulnerableTimer > 0.0f; }
    bool hasShield() const { return m_hasShield; }
    void setShield(bool active) { m_hasShield = active; }
    bool hasCarpetDash() const { return m_hasCarpetDash; }
    void setCarpetDash(bool active) { m_hasCarpetDash = active; }

    float getForwardSpeed() const { return m_forwardSpeed; }
    void setForwardSpeed(float speed) { m_forwardSpeed = speed; }
    int getCharacterIndex() const { return m_characterIndex; }
    void setCharacter(int index);

private:
    int m_characterIndex;
    Mesh* m_characterMesh;

    // Spatial & kinematic properties
    glm::vec3 m_position;
    int m_currentLane; // -1 = Left, 0 = Center, 1 = Right
    int m_targetLane;
    float m_laneX;
    float m_forwardSpeed;
    float m_verticalVelocity;
    bool m_isGrounded;

    // Animation state machine
    AnimationState m_animState;
    float m_stateTimer;
    float m_runCycleTime;
    float m_invulnerableTimer;

    // Power-up & life states
    bool m_hasShield;
    bool m_hasCarpetDash;
    int m_lives;

    // Input buffering & smooth transitions
    float m_jumpBufferTimer;
    bool m_pendingSlideOnLand;
    float m_dodgeTimer;
    float m_twirlTimer;

    // Animation procedural parameters
    float m_bounceOffset;
    float m_tiltAngle;
    float m_heightScale;
    float m_targetHeightScale;
    float m_squashStretchY;

    void updateAnimation(float dt);
    void loadCharacterMesh();
};

#endif // PLAYER_H
