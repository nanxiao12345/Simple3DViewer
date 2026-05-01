#pragma once

#include <glm/glm.hpp>

class Camera final {
public:
    Camera();

    void setViewport(int width, int height);

    void processRotate(float dx, float dy);
    void processPan(float dx, float dy);
    void processZoom(float delta);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;
    glm::vec3 getPosition() const;

    float getDistance() const { return m_distance; }

private:
    void updateVectors();

    float m_yaw{ -90.0f };
    float m_pitch{ 0.0f };

    float m_distance{ 5.0f };
    glm::vec3 m_target{ 0.0f, 0.0f, 0.0f };

    int m_viewportWidth{ 1280 };
    int m_viewportHeight{ 720 };

    float m_fovDegrees{ 45.0f };
    float m_nearPlane{ 0.1f };
    float m_farPlane{ 500.0f };
};
