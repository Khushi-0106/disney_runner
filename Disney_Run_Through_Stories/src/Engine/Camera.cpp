#include "Camera.h"
#include <cmath>
#include <algorithm>

Camera::Camera(glm::vec3 offset)
    : m_offset(offset),
      m_currentPos(0.0f, 4.6f, 8.8f),
      m_currentTarget(0.0f, 1.3f, -14.0f),
      m_followSpeed(9.0f),
      m_trauma(0.0f),
      m_shakeTime(0.0f),
      m_shakeOffset(0.0f),
      m_shakeRot(0.0f),
      m_isCinematic(false),
      m_cinematicTimer(0.0f)
{
}

void Camera::reset() {
    m_currentPos = glm::vec3(0.0f, 4.6f, 8.8f);
    m_currentTarget = glm::vec3(0.0f, 1.3f, -14.0f);
    m_trauma = 0.0f;
    m_shakeOffset = glm::vec3(0.0f);
    m_shakeRot = glm::vec3(0.0f);
    m_isCinematic = false;
    m_cinematicTimer = 0.0f;
}

void Camera::addTrauma(float amount) {
    m_trauma = std::min(1.0f, m_trauma + amount);
}

void Camera::update(float dt, const glm::vec3& targetPos, bool isGameOver) {
    m_shakeTime += dt;

    if (isGameOver && !m_isCinematic) {
        m_isCinematic = true;
        m_cinematicTimer = 0.0f;
    }

    if (m_isCinematic) {
        m_cinematicTimer += dt;
        // Cinematic camera orbits to dramatic low-angle side/front view of capture
        float angle = std::min(m_cinematicTimer * 0.9f, 1.35f);
        glm::vec3 cinematicOffset = glm::vec3(
            std::sin(angle) * 5.0f,
            1.8f - std::min(m_cinematicTimer * 0.2f, 0.6f),
            std::cos(angle) * 4.5f
        );
        glm::vec3 desiredPos = targetPos + cinematicOffset;
        glm::vec3 desiredTarget = targetPos + glm::vec3(0.0f, 1.2f, -1.0f);

        m_currentPos = glm::mix(m_currentPos, desiredPos, std::min(1.0f, dt * 5.0f));
        m_currentTarget = glm::mix(m_currentTarget, desiredTarget, std::min(1.0f, dt * 5.0f));
    } else {
        // Standard third-person chase camera
        glm::vec3 desiredPos = targetPos + m_offset;
        glm::vec3 desiredTarget = targetPos + glm::vec3(0.0f, 1.3f, -14.0f);

        // Smooth damping
        float factor = std::min(1.0f, dt * m_followSpeed);
        m_currentPos.x = glm::mix(m_currentPos.x, desiredPos.x, factor * 0.7f); // softer lateral lag
        m_currentPos.y = glm::mix(m_currentPos.y, desiredPos.y, factor);
        m_currentPos.z = desiredPos.z; // strict forward tracking to avoid distance drift

        m_currentTarget.x = glm::mix(m_currentTarget.x, desiredTarget.x, factor * 0.8f);
        m_currentTarget.y = glm::mix(m_currentTarget.y, desiredTarget.y, factor);
        m_currentTarget.z = desiredTarget.z;
    }

    // Process Trauma & Screen Shake (quadratic decay)
    if (m_trauma > 0.001f) {
        float shakeStrength = m_trauma * m_trauma; // Non-linear response
        float t = m_shakeTime * 28.0f;
        
        m_shakeOffset = glm::vec3(
            std::sin(t * 1.1f) * 0.35f * shakeStrength,
            std::cos(t * 1.3f) * 0.28f * shakeStrength,
            std::sin(t * 0.9f) * 0.15f * shakeStrength
        );

        m_shakeRot = glm::vec3(
            std::sin(t * 1.4f) * 0.05f * shakeStrength,
            std::cos(t * 1.2f) * 0.06f * shakeStrength,
            std::sin(t * 1.7f) * 0.08f * shakeStrength
        );

        // Decay trauma linearly over time
        m_trauma = std::max(0.0f, m_trauma - dt * 1.2f);
    } else {
        m_trauma = 0.0f;
        m_shakeOffset = glm::vec3(0.0f);
        m_shakeRot = glm::vec3(0.0f);
    }
}

glm::mat4 Camera::getViewMatrix() const {
    glm::vec3 eye = m_currentPos + m_shakeOffset;
    glm::vec3 center = m_currentTarget;
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::mat4 view = glm::lookAt(eye, center, up);

    if (m_trauma > 0.001f) {
        view = glm::rotate(view, m_shakeRot.x, glm::vec3(1.0f, 0.0f, 0.0f));
        view = glm::rotate(view, m_shakeRot.y, glm::vec3(0.0f, 1.0f, 0.0f));
        view = glm::rotate(view, m_shakeRot.z, glm::vec3(0.0f, 0.0f, 1.0f));
    }

    return view;
}

glm::mat4 Camera::getProjectionMatrix(float aspect, float fov, float zNear, float zFar) const {
    return glm::perspective(glm::radians(fov), aspect, zNear, zFar);
}
