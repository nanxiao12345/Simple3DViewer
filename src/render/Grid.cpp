#include "Grid.h"

#include <vector>

#include <glm/gtc/type_ptr.hpp>

#include "render/Shader.h"

struct GridVertex {
    glm::vec3 pos;
    glm::vec3 color;
};

Grid::Grid() {
    std::vector<GridVertex> verts;

    const int half = 10;
    const float step = 1.0f;
    const glm::vec3 majorColor(0.35f, 0.35f, 0.38f);
    const glm::vec3 minorColor(0.20f, 0.20f, 0.22f);

    for (int i = -half; i <= half; ++i) {
        const bool major = (i % 5 == 0);
        const glm::vec3 c = major ? majorColor : minorColor;

        // Lines parallel to X (vary Z)
        verts.push_back({glm::vec3(-half * step, 0.0f, i * step), c});
        verts.push_back({glm::vec3(half * step, 0.0f, i * step), c});

        // Lines parallel to Z (vary X)
        verts.push_back({glm::vec3(i * step, 0.0f, -half * step), c});
        verts.push_back({glm::vec3(i * step, 0.0f, half * step), c});
    }

    // Axes
    verts.push_back({glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.1f, 0.1f)});
    verts.push_back({glm::vec3(3.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.1f, 0.1f)});

    verts.push_back({glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.1f, 1.0f, 0.1f)});
    verts.push_back({glm::vec3(0.0f, 3.0f, 0.0f), glm::vec3(0.1f, 1.0f, 0.1f)});

    verts.push_back({glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.1f, 0.1f, 1.0f)});
    verts.push_back({glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.1f, 0.1f, 1.0f)});

    m_vertexCount = static_cast<GLsizei>(verts.size());

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(verts.size() * sizeof(GridVertex)), verts.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GridVertex), (void*)offsetof(GridVertex, pos));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GridVertex), (void*)offsetof(GridVertex, color));

    glBindVertexArray(0);
}

Grid::Grid(Grid&& other) noexcept {
    *this = std::move(other);
}

Grid& Grid::operator=(Grid&& other) noexcept {
    if (this == &other) return *this;
    release();
    m_vao = other.m_vao;
    m_vbo = other.m_vbo;
    m_vertexCount = other.m_vertexCount;
    other.m_vao = 0;
    other.m_vbo = 0;
    other.m_vertexCount = 0;
    return *this;
}

Grid::~Grid() {
    release();
}

void Grid::release() {
    if (m_vbo) glDeleteBuffers(1, &m_vbo);
    if (m_vao) glDeleteVertexArrays(1, &m_vao);
    m_vbo = 0;
    m_vao = 0;
    m_vertexCount = 0;
}

void Grid::draw(const Shader& shader, const glm::mat4& /*viewProj*/) const {
    shader.use();
    glBindVertexArray(m_vao);
    glDrawArrays(GL_LINES, 0, m_vertexCount);
    glBindVertexArray(0);
}
