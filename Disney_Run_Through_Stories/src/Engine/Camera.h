#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    Camera(glm::vec3 offset = glm::vec3(0.0f, 4.6f, 8.8f));

    void update(float dt, const glm::vec3& targetPos, bool isGameOver = false);
    
    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix(float aspect, float fov = 55.0f, float zNear = 0.1f, float zFar = 150.0f) const;

    void addTrauma(float amount);
    void reset();

    glm::vec3 getPosition() const { return m_currentPos; }
    glm::vec3 getTarget() const { return m_currentTarget; }

    void setCinematicMode(bool enabled) { m_isCinematic = enabled; }
    bool isCinematic() const { return m_isCinematic; }

private:
    glm::vec3 m_offset;
    glm::vec3 m_currentPos;
    glm::vec3 m_currentTarget;
    
    // Smooth damping
    float m_followSpeed;
    
    // Trauma Screen Shake
    float m_trauma;
    float m_shakeTime;
    glm::vec3 m_shakeOffset;
    glm::vec3 m_shakeRot;

    // Cinematic capture state
    bool m_isCinematic;
    float m_cinematicTimer;
};

#endif // CAMERA_H
