#include "Shader.h"

#include <QDebug>

#include <utility>

namespace {
std::string getGlInfoLog(GLuint obj, bool isProgram) {
    GLint len = 0;
    if (isProgram) {
        glGetProgramiv(obj, GL_INFO_LOG_LENGTH, &len);
    } else {
        glGetShaderiv(obj, GL_INFO_LOG_LENGTH, &len);
    }

    if (len <= 1) {
        return {};
    }

    std::string log;
    log.resize(static_cast<size_t>(len));
    GLsizei written = 0;
    if (isProgram) {
        glGetProgramInfoLog(obj, len, &written, log.data());
    } else {
        glGetShaderInfoLog(obj, len, &written, log.data());
    }
    if (written > 0 && written < len) {
        log.resize(static_cast<size_t>(written));
    }
    return log;
}
}

Shader::Shader(Shader&& other) noexcept {
    m_programId = other.m_programId;
    other.m_programId = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this == &other) return *this;
    if (m_programId != 0) {
        glDeleteProgram(m_programId);
    }
    m_programId = other.m_programId;
    other.m_programId = 0;
    return *this;
}

Shader::~Shader() {
    if (m_programId != 0) {
        glDeleteProgram(m_programId);
        m_programId = 0;
    }
}

GLuint Shader::compileStage(GLenum type, const std::string& src, std::string* errorLog) {
    GLuint shader = glCreateShader(type);
    const char* cstr = src.c_str();
    glShaderSource(shader, 1, &cstr, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        const std::string log = getGlInfoLog(shader, false);
        if (errorLog) *errorLog = log;
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

bool Shader::loadFromSource(const std::string& vertexSrc, const std::string& fragmentSrc, std::string* errorLog) {
    if (m_programId != 0) {
        glDeleteProgram(m_programId);
        m_programId = 0;
    }

    std::string vLog;
    std::string fLog;

    GLuint vs = compileStage(GL_VERTEX_SHADER, vertexSrc, &vLog);
    if (!vs) {
        if (errorLog) *errorLog = vLog;
        return false;
    }

    GLuint fs = compileStage(GL_FRAGMENT_SHADER, fragmentSrc, &fLog);
    if (!fs) {
        glDeleteShader(vs);
        if (errorLog) *errorLog = fLog;
        return false;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        const std::string log = getGlInfoLog(program, true);
        if (errorLog) *errorLog = log;
        glDeleteProgram(program);
        return false;
    }

    m_programId = program;
    return true;
}

void Shader::use() const {
    glUseProgram(m_programId);
}

void Shader::setMat4(const char* name, const glm::mat4& value) const {
    const GLint loc = glGetUniformLocation(m_programId, name);
    if (loc >= 0) glUniformMatrix4fv(loc, 1, GL_FALSE, &value[0][0]);
}

void Shader::setVec3(const char* name, const glm::vec3& value) const {
    const GLint loc = glGetUniformLocation(m_programId, name);
    if (loc >= 0) glUniform3fv(loc, 1, &value[0]);
}

void Shader::setFloat(const char* name, float value) const {
    const GLint loc = glGetUniformLocation(m_programId, name);
    if (loc >= 0) glUniform1f(loc, value);
}

void Shader::setInt(const char* name, int value) const {
    const GLint loc = glGetUniformLocation(m_programId, name);
    if (loc >= 0) glUniform1i(loc, value);
}
