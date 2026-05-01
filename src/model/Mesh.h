#pragma once

#include <vector>

#include <glm/glm.hpp>

#include "model/Vertex.h"
#include "third_party/glad/include/glad/glad.h"

class Shader;

class Mesh final {
public:
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;
    ~Mesh();

    void draw(const Shader& shader) const;

private:
    void release();

    std::vector<Vertex> m_vertices;
    std::vector<unsigned int> m_indices;

    GLuint m_vao{0};
    GLuint m_vbo{0};
    GLuint m_ebo{0};
};
