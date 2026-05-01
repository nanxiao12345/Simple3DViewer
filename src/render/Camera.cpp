#include "Camera.h"

#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>

namespace {
constexpr float kRotateSpeed = 0.25f;
constexpr float kPanSpeed = 0.0025f;
constexpr float kZoomSpeed = 0.15f;
}

Camera::Camera() = default;

void Camera::setViewport(int width, int height) {
    m_viewportWidth = std::max(1, width);
    m_viewportHeight = std::max(1, height);
}

void Camera::processRotate(float dx, float dy) {
    m_yaw += dx * kRotateSpeed;
    m_pitch += -dy * kRotateSpeed;
    m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);
}

void Camera::processPan(float dx, float dy) {
    const glm::vec3 pos = getPosition();
    const glm::vec3 forward = glm::normalize(m_target - pos);
    const glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));
    const glm::vec3 up = glm::normalize(glm::cross(right, forward));

    const float scale = m_distance * kPanSpeed;
    m_target += (-right * dx + up * dy) * scale;
}

void Camera::processZoom(float delta) {
    m_distance *= (1.0f - delta * kZoomSpeed);
    m_distance = std::clamp(m_distance, 0.5f, 200.0f);
}

glm::vec3 Camera::getPosition() const {
    const float yawRad = glm::radians(m_yaw);
    const float pitchRad = glm::radians(m_pitch);

    glm::vec3 dir;
    dir.x = std::cos(yawRad) * std::cos(pitchRad);
    dir.y = std::sin(pitchRad);
    dir.z = std::sin(yawRad) * std::cos(pitchRad);
    dir = glm::normalize(dir);

    return m_target - dir * m_distance;
}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(getPosition(), m_target, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::getProjectionMatrix() const {
    const float aspect = static_cast<float>(m_viewportWidth) / static_cast<float>(m_viewportHeight);
    return glm::perspective(glm::radians(m_fovDegrees), aspect, m_nearPlane, m_farPlane);
}
