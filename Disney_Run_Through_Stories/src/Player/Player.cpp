#include "Player.h"
#include "../Engine/OrganicMesh.h"
#include "../Engine/AudioManager.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <algorithm>

const float LANE_WIDTH = 2.5f;
const float BASE_SPEED = 14.0f;
const float GRAVITY = -29.0f;
const float JUMP_VELOCITY = 12.8f;

Player::Player()
    : m_characterIndex(0),
      m_characterMesh(nullptr),
      m_position(0.0f, 0.0f, 0.0f),
      m_currentLane(0),
      m_targetLane(0),
      m_laneX(0.0f),
      m_forwardSpeed(BASE_SPEED),
      m_verticalVelocity(0.0f),
      m_isGrounded(true),
      m_animState(AnimationState::Running),
      m_stateTimer(0.0f),
      m_runCycleTime(0.0f),
      m_invulnerableTimer(0.0f),
      m_hasShield(false),
      m_hasCarpetDash(false),
      m_lives(0),
      m_jumpBufferTimer(0.0f),
      m_pendingSlideOnLand(false),
      m_dodgeTimer(0.0f),
      m_twirlTimer(0.0f),
      m_bounceOffset(0.0f),
      m_tiltAngle(0.0f),
      m_heightScale(1.0f),
      m_targetHeightScale(1.0f),
      m_squashStretchY(1.0f)
{
}

Player::~Player() {
    if (m_characterMesh) {
        delete m_characterMesh;
    }
}

void Player::init(int characterIndex) {
    m_characterIndex = characterIndex;
    loadCharacterMesh();
    reset();
}

void Player::setCharacter(int index) {
    m_characterIndex = index;
    loadCharacterMesh();
}

void Player::loadCharacterMesh() {
    if (m_characterMesh) {
        delete m_characterMesh;
        m_characterMesh = nullptr;
    }

    switch (m_characterIndex) {
        case 0: m_characterMesh = OrganicMesh::createCinderellaMesh(); break;
        case 1: m_characterMesh = OrganicMesh::createSnowWhiteMesh(); break;
        case 2: m_characterMesh = OrganicMesh::createAladdinMesh(); break;
        case 3: m_characterMesh = OrganicMesh::createRapunzelMesh(); break;
        case 4: m_characterMesh = OrganicMesh::createSimbaMesh(); break;
        case 5: m_characterMesh = OrganicMesh::createArielMesh(); break;
        case 6: m_characterMesh = OrganicMesh::createPeterPanMesh(); break;
        case 7: m_characterMesh = OrganicMesh::createElsaMesh(); break;
        default: m_characterMesh = OrganicMesh::createCinderellaMesh(); break;
    }
}

void Player::reset() {
    m_position = glm::vec3(0.0f, 0.0f, 0.0f);
    m_currentLane = 0;
    m_targetLane = 0;
    m_laneX = 0.0f;
    m_forwardSpeed = BASE_SPEED;
    m_verticalVelocity = 0.0f;
    m_isGrounded = true;
    m_animState = AnimationState::Running;
    m_stateTimer = 0.0f;
    m_runCycleTime = 0.0f;
    m_invulnerableTimer = 0.0f;
    m_hasShield = false;
    m_hasCarpetDash = false;
    m_lives = 0;
    m_jumpBufferTimer = 0.0f;
    m_pendingSlideOnLand = false;
    m_dodgeTimer = 0.0f;
    m_twirlTimer = 0.0f;
    m_bounceOffset = 0.0f;
    m_tiltAngle = 0.0f;
    m_heightScale = 1.0f;
    m_targetHeightScale = 1.0f;
    m_squashStretchY = 1.0f;
}

void Player::moveLeft() {
    if (m_animState == AnimationState::Defeat || m_animState == AnimationState::Victory) return;
    if (m_targetLane > -1) {
        m_targetLane--;
        m_dodgeTimer = 0.18f;
        // Only switch animState to Dodging if currently Running; never cancel Jumping or Sliding!
        if (m_animState == AnimationState::Running) {
            m_animState = AnimationState::Dodging;
            m_stateTimer = 0.18f;
        }
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
    }
}

void Player::moveRight() {
    if (m_animState == AnimationState::Defeat || m_animState == AnimationState::Victory) return;
    if (m_targetLane < 1) {
        m_targetLane++;
        m_dodgeTimer = 0.18f;
        if (m_animState == AnimationState::Running) {
            m_animState = AnimationState::Dodging;
            m_stateTimer = 0.18f;
        }
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
    }
}

void Player::jump() {
    if (m_animState == AnimationState::Defeat || m_animState == AnimationState::Victory) return;
    if (m_isGrounded) {
        // Cancel slide if sliding
        m_targetHeightScale = 1.0f;
        m_heightScale = 1.0f;
        m_pendingSlideOnLand = false;
        m_jumpBufferTimer = 0.0f;
        m_animState = AnimationState::JumpAnticipation;
        m_stateTimer = 0.04f; // Snappy spring anticipation
        AudioManager::getInstance().playSound(SoundEffect::Jump);
    } else {
        // Buffer jump slightly before landing
        m_jumpBufferTimer = 0.15f;
    }
}

void Player::slide() {
    if (m_animState == AnimationState::Defeat || m_animState == AnimationState::Victory) return;
    if (m_isGrounded) {
        m_animState = AnimationState::Sliding;
        m_stateTimer = 0.72f;
        m_targetHeightScale = 0.45f;
        m_pendingSlideOnLand = false;
        AudioManager::getInstance().playSound(SoundEffect::Slide);
    } else {
        // Quick dive to ground and auto-slide on landing
        m_verticalVelocity = std::min(m_verticalVelocity, -20.0f);
        m_pendingSlideOnLand = true;
    }
}

void Player::takeDamage(int tier) {
    if (m_invulnerableTimer > 0.0f) return;

    if (tier == 1) { // Slight Touch / Graze Warning (never kills)
        m_animState = AnimationState::Stumbling;
        m_stateTimer = 0.55f;
        m_invulnerableTimer = 0.8f;
        m_forwardSpeed = std::max(BASE_SPEED * 0.78f, m_forwardSpeed - 2.5f);
        AudioManager::getInstance().playSound(SoundEffect::Warning);
        return;
    }

    if (m_hasShield) {
        m_hasShield = false;
        m_invulnerableTimer = 1.4f;
        m_animState = AnimationState::HitReaction;
        m_stateTimer = 0.35f;
        AudioManager::getInstance().playSound(SoundEffect::ShieldHit);
        return;
    }

    // Complete crash (Tier 2 or 3): Check if player has an Extra Heart Life!
    if (m_lives > 0) {
        m_lives--;
        m_invulnerableTimer = 2.0f; // 2s recovery invulnerability
        m_animState = AnimationState::HitReaction;
        m_stateTimer = 0.55f;
        m_forwardSpeed = std::max(BASE_SPEED * 0.75f, m_forwardSpeed - 3.0f);
        AudioManager::getInstance().playSound(SoundEffect::ShieldHit);
        return;
    }

    // No lives left -> Complete crash ends the game!
    m_animState = AnimationState::Defeat;
    m_stateTimer = 2.0f;
    m_forwardSpeed = 0.0f;
    AudioManager::getInstance().playSound(SoundEffect::GameOver);
}

void Player::activatePowerUp() {
    m_animState = AnimationState::PowerUpActivation;
    m_stateTimer = 0.45f;
    m_twirlTimer = 0.45f;
    AudioManager::getInstance().playSound(SoundEffect::PowerUp);
}

void Player::triggerCelebrationSpin() {
    m_twirlTimer = 0.75f;
}

void Player::triggerVictory() {
    m_animState = AnimationState::Victory;
    m_stateTimer = 3.0f;
    m_forwardSpeed = 0.0f;
    AudioManager::getInstance().playSound(SoundEffect::Victory);
}

void Player::update(float dt) {
    if (m_invulnerableTimer > 0.0f) {
        m_invulnerableTimer -= dt;
    }
    if (m_jumpBufferTimer > 0.0f) {
        m_jumpBufferTimer -= dt;
    }
    if (m_dodgeTimer > 0.0f) {
        m_dodgeTimer -= dt;
    }
    if (m_twirlTimer > 0.0f) {
        m_twirlTimer -= dt;
    }

    if (m_animState != AnimationState::Defeat && m_animState != AnimationState::Victory) {
        // Continuous forward running movement into the Disney story
        m_position.z -= m_forwardSpeed * dt;

        // Accelerate gently over distance
        m_forwardSpeed = std::min(26.0f, m_forwardSpeed + dt * 0.08f);
    }

    // Smooth lateral lane tracking (snappy spring lerp)
    float targetX = m_targetLane * LANE_WIDTH;
    float dx = targetX - m_laneX;
    m_laneX += dx * std::min(1.0f, dt * 16.0f);
    m_position.x = m_laneX;

    // Smooth height scale interpolation (slide <-> stand)
    m_heightScale = glm::mix(m_heightScale, m_targetHeightScale, std::min(1.0f, dt * 18.0f));

    // Lateral tilt angle during dodge
    float targetTilt = -dx * 0.14f;
    m_tiltAngle = glm::mix(m_tiltAngle, targetTilt, std::min(1.0f, dt * 14.0f));

    // Jump anticipation triggering actual jump
    if (m_animState == AnimationState::JumpAnticipation) {
        m_squashStretchY = 0.84f;
        m_stateTimer -= dt;
        if (m_stateTimer <= 0.0f) {
            m_verticalVelocity = JUMP_VELOCITY;
            m_isGrounded = false;
            m_animState = AnimationState::Jumping;
            m_squashStretchY = 1.24f; // Stretch on leap
        }
    }

    // Vertical Jump Arc Physics (Euler integration)
    if (!m_isGrounded) {
        m_position.y += m_verticalVelocity * dt;
        m_verticalVelocity += GRAVITY * dt;

        if (m_verticalVelocity < -2.0f && m_animState == AnimationState::Jumping) {
            m_animState = AnimationState::Falling;
            m_squashStretchY = 1.06f;
        }

        // Ground contact collision
        if (m_position.y <= 0.0f) {
            m_position.y = 0.0f;
            m_verticalVelocity = 0.0f;
            m_isGrounded = true;
            AudioManager::getInstance().playSound(SoundEffect::Land);

            if (m_pendingSlideOnLand) {
                m_pendingSlideOnLand = false;
                m_animState = AnimationState::Sliding;
                m_stateTimer = 0.72f;
                m_targetHeightScale = 0.45f;
                AudioManager::getInstance().playSound(SoundEffect::Slide);
            } else if (m_jumpBufferTimer > 0.0f) {
                m_jumpBufferTimer = 0.0f;
                m_animState = AnimationState::JumpAnticipation;
                m_stateTimer = 0.03f;
                AudioManager::getInstance().playSound(SoundEffect::Jump);
            } else {
                m_animState = AnimationState::Landing;
                m_stateTimer = 0.12f;
                m_squashStretchY = 0.84f; // Cushioned landing squash
            }
        }
    }

    updateAnimation(dt);
}

void Player::updateAnimation(float dt) {
    m_runCycleTime += dt * (m_forwardSpeed / BASE_SPEED) * 12.0f;

    // Process timed animation state returns
    if (m_stateTimer > 0.0f && m_animState != AnimationState::JumpAnticipation) {
        m_stateTimer -= dt;
        if (m_stateTimer <= 0.0f) {
            if (m_animState == AnimationState::Sliding) {
                m_targetHeightScale = 1.0f;
                m_animState = AnimationState::Running;
            } else if (m_animState == AnimationState::Dodging ||
                       m_animState == AnimationState::Landing ||
                       m_animState == AnimationState::Stumbling ||
                       m_animState == AnimationState::HitReaction ||
                       m_animState == AnimationState::PowerUpActivation) {
                m_animState = AnimationState::Running;
                m_squashStretchY = 1.0f;
            }
        }
    }

    // Natural running cadence bounce & smooth squash recovery
    if (m_isGrounded && (m_animState == AnimationState::Running || m_animState == AnimationState::Dodging)) {
        m_bounceOffset = std::abs(std::sin(m_runCycleTime)) * 0.20f;
        float targetSquash = 1.0f + std::sin(m_runCycleTime * 2.0f) * 0.07f;
        m_squashStretchY = glm::mix(m_squashStretchY, targetSquash, std::min(1.0f, dt * 16.0f));
    } else if (m_animState == AnimationState::Sliding) {
        m_bounceOffset = -0.32f;
        m_squashStretchY = glm::mix(m_squashStretchY, 0.92f, std::min(1.0f, dt * 12.0f));
    } else {
        m_bounceOffset = 0.0f;
        m_squashStretchY = glm::mix(m_squashStretchY, 1.0f, std::min(1.0f, dt * 10.0f));
    }
}

AABB Player::getBoundingBox() const {
    AABB box;
    float halfW = 0.45f;
    float currentHeight = 2.1f * m_heightScale;
    
    box.min = glm::vec3(m_position.x - halfW, m_position.y, m_position.z - 0.4f);
    box.max = glm::vec3(m_position.x + halfW, m_position.y + currentHeight, m_position.z + 0.4f);
    return box;
}

void Player::render(const Shader& shader) const {
    if (!m_characterMesh) return;

    // Flicker when invulnerable
    if (m_invulnerableTimer > 0.0f) {
        int flicker = (int)(m_invulnerableTimer * 18.0f) % 2;
        if (flicker == 0) return;
    }

    glm::mat4 model(1.0f);
    // 1. World Translation with bouncy footfall
    model = glm::translate(model, glm::vec3(m_position.x, m_position.y + m_bounceOffset, m_position.z));

    // 2. Enhanced Disney Sprint Dynamics:
    if (m_twirlTimer > 0.0f) {
        float spinAngle = (m_twirlTimer / 0.75f) * glm::radians(360.0f);
        model = glm::rotate(model, spinAngle, glm::vec3(0.0f, 1.0f, 0.0f));
    }

    if (m_animState == AnimationState::Running || m_animState == AnimationState::Dodging) {
        // Forward athletic sprint pitch (leaning into the wind!)
        float forwardSprintPitch = glm::radians(-11.0f);
        model = glm::rotate(model, forwardSprintPitch, glm::vec3(1.0f, 0.0f, 0.0f));

        // Rhythmic hip and shoulder counter-twist
        float hipTwist = std::sin(m_runCycleTime) * glm::radians(9.0f);
        model = glm::rotate(model, hipTwist, glm::vec3(0.0f, 1.0f, 0.0f));

        // Joyful lateral sway roll
        float swayRoll = std::cos(m_runCycleTime) * glm::radians(5.0f);
        model = glm::rotate(model, swayRoll + m_tiltAngle, glm::vec3(0.0f, 0.0f, 1.0f));
    } else {
        // Lateral tilt during dodging/airborne
        model = glm::rotate(model, m_tiltAngle, glm::vec3(0.0f, 0.0f, 1.0f));
    }

    // Aerodynamic jumping & falling arch
    if (m_animState == AnimationState::Jumping) {
        float jumpArch = glm::radians(-16.0f);
        model = glm::rotate(model, jumpArch, glm::vec3(1.0f, 0.0f, 0.0f));
    } else if (m_animState == AnimationState::Falling) {
        float fallPitch = glm::radians(8.0f);
        model = glm::rotate(model, fallPitch, glm::vec3(1.0f, 0.0f, 0.0f));
    }

    // 3. Stumble wobble
    if (m_animState == AnimationState::Stumbling) {
        float wobble = std::sin(m_stateTimer * 25.0f) * 0.28f;
        model = glm::rotate(model, wobble, glm::vec3(0.0f, 1.0f, 0.0f));
    }

    // 4. Slide pitch tilt (sleek baseball slide)
    if (m_animState == AnimationState::Sliding) {
        model = glm::rotate(model, glm::radians(42.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    }

    // 5. Defeat collapse
    if (m_animState == AnimationState::Defeat) {
        model = glm::rotate(model, glm::radians(-75.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    }

    // 6. Volume-preserving cute squash & stretch
    float horizontalScale = 1.0f / std::sqrt(std::max(0.25f, m_squashStretchY));
    model = glm::scale(model, glm::vec3(horizontalScale, m_squashStretchY * m_heightScale, horizontalScale));

    shader.setMat4("u_Model", model);
    m_characterMesh->draw();
}
