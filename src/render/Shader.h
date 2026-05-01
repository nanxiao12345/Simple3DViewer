#pragma once

#include <string>

#include <glm/glm.hpp>

#include "third_party/glad/include/glad/glad.h"

class Shader final {
public:
    Shader() = default;
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    ~Shader();

    bool loadFromSource(const std::string& vertexSrc, const std::string& fragmentSrc, std::string* errorLog = nullptr);

    void use() const;
    GLuint id() const { return m_programId; }

    void setMat4(const char* name, const glm::mat4& value) const;
    void setVec3(const char* name, const glm::vec3& value) const;
    void setFloat(const char* name, float value) const;
    void setInt(const char* name, int value) const;

    explicit operator bool() const { return m_programId != 0; }

private:
    static GLuint compileStage(GLenum type, const std::string& src, std::string* errorLog);

    GLuint m_programId{0};
};
