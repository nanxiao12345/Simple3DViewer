#pragma once

#include <memory>
#include <string>
#include <vector>

#include <glm/glm.hpp>

class Mesh;
class Shader;

class Model final {
public:
    Model();
    ~Model();

    bool loadModel(const std::string& path, std::string* error = nullptr);
    void draw(const Shader& shader) const;

    glm::vec3 getCenter() const { return m_center; }
    float getRadius() const { return m_radius; }

private:
    void resetBounds();
    void expandBounds(const glm::vec3& p);

    std::vector<std::unique_ptr<Mesh>> m_meshes;

    bool m_hasBounds{false};
    glm::vec3 m_min{0.0f};
    glm::vec3 m_max{0.0f};
    glm::vec3 m_center{0.0f};
    float m_radius{1.0f};
};
