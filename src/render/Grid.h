#pragma once

#include <glm/glm.hpp>

#include "third_party/glad/include/glad/glad.h"

class Shader;

class Grid final {
public:
    Grid();
    Grid(const Grid&) = delete;
    Grid& operator=(const Grid&) = delete;
    Grid(Grid&& other) noexcept;
    Grid& operator=(Grid&& other) noexcept;
    ~Grid();

    void draw(const Shader& shader, const glm::mat4& viewProj) const;

private:
    void release();

    GLuint m_vao{0};
    GLuint m_vbo{0};
    GLsizei m_vertexCount{0};
};
