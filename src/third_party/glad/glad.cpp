#include "glad/glad.h"

#include <QOpenGLContext>

PFNGLGENVERTEXARRAYSPROC glad_glGenVertexArrays = nullptr;
PFNGLBINDVERTEXARRAYPROC glad_glBindVertexArray = nullptr;
PFNGLDELETEVERTEXARRAYSPROC glad_glDeleteVertexArrays = nullptr;

PFNGLGENBUFFERSPROC glad_glGenBuffers = nullptr;
PFNGLBINDBUFFERPROC glad_glBindBuffer = nullptr;
PFNGLBUFFERDATAPROC glad_glBufferData = nullptr;
PFNGLDELETEBUFFERSPROC glad_glDeleteBuffers = nullptr;

PFNGLENABLEVERTEXATTRIBARRAYPROC glad_glEnableVertexAttribArray = nullptr;
PFNGLVERTEXATTRIBPOINTERPROC glad_glVertexAttribPointer = nullptr;

PFNGLCREATESHADERPROC glad_glCreateShader = nullptr;
PFNGLSHADERSOURCEPROC glad_glShaderSource = nullptr;
PFNGLCOMPILESHADERPROC glad_glCompileShader = nullptr;
PFNGLGETSHADERIVPROC glad_glGetShaderiv = nullptr;
PFNGLGETSHADERINFOLOGPROC glad_glGetShaderInfoLog = nullptr;
PFNGLDELETESHADERPROC glad_glDeleteShader = nullptr;

PFNGLCREATEPROGRAMPROC glad_glCreateProgram = nullptr;
PFNGLATTACHSHADERPROC glad_glAttachShader = nullptr;
PFNGLLINKPROGRAMPROC glad_glLinkProgram = nullptr;
PFNGLGETPROGRAMIVPROC glad_glGetProgramiv = nullptr;
PFNGLGETPROGRAMINFOLOGPROC glad_glGetProgramInfoLog = nullptr;
PFNGLDELETEPROGRAMPROC glad_glDeleteProgram = nullptr;
PFNGLUSEPROGRAMPROC glad_glUseProgram = nullptr;

PFNGLGETUNIFORMLOCATIONPROC glad_glGetUniformLocation = nullptr;
PFNGLUNIFORMMATRIX4FVPROC glad_glUniformMatrix4fv = nullptr;
PFNGLUNIFORM3FVPROC glad_glUniform3fv = nullptr;
PFNGLUNIFORM1FPROC glad_glUniform1f = nullptr;
PFNGLUNIFORM1IPROC glad_glUniform1i = nullptr;

PFNGLENABLEPROC glad_glEnable = nullptr;
PFNGLCULLFACEPROC glad_glCullFace = nullptr;

PFNGLVIEWPORTPROC glad_glViewport = nullptr;
PFNGLCLEARCOLORPROC glad_glClearColor = nullptr;
PFNGLCLEARPROC glad_glClear = nullptr;

PFNGLPOLYGONMODEPROC glad_glPolygonMode = nullptr;

PFNGLDRAWELEMENTSPROC glad_glDrawElements = nullptr;
PFNGLDRAWARRAYSPROC glad_glDrawArrays = nullptr;

namespace {
template <typename T>
bool loadProc(T& out, const char* name) {
    QOpenGLContext* ctx = QOpenGLContext::currentContext();
    if (!ctx) return false;

    out = reinterpret_cast<T>(ctx->getProcAddress(name));
    return out != nullptr;
}
}

int gladLoadGL(void) {
    bool ok = true;

    ok = ok && loadProc(glad_glGenVertexArrays, "glGenVertexArrays");
    ok = ok && loadProc(glad_glBindVertexArray, "glBindVertexArray");
    ok = ok && loadProc(glad_glDeleteVertexArrays, "glDeleteVertexArrays");

    ok = ok && loadProc(glad_glGenBuffers, "glGenBuffers");
    ok = ok && loadProc(glad_glBindBuffer, "glBindBuffer");
    ok = ok && loadProc(glad_glBufferData, "glBufferData");
    ok = ok && loadProc(glad_glDeleteBuffers, "glDeleteBuffers");

    ok = ok && loadProc(glad_glEnableVertexAttribArray, "glEnableVertexAttribArray");
    ok = ok && loadProc(glad_glVertexAttribPointer, "glVertexAttribPointer");

    ok = ok && loadProc(glad_glCreateShader, "glCreateShader");
    ok = ok && loadProc(glad_glShaderSource, "glShaderSource");
    ok = ok && loadProc(glad_glCompileShader, "glCompileShader");
    ok = ok && loadProc(glad_glGetShaderiv, "glGetShaderiv");
    ok = ok && loadProc(glad_glGetShaderInfoLog, "glGetShaderInfoLog");
    ok = ok && loadProc(glad_glDeleteShader, "glDeleteShader");

    ok = ok && loadProc(glad_glCreateProgram, "glCreateProgram");
    ok = ok && loadProc(glad_glAttachShader, "glAttachShader");
    ok = ok && loadProc(glad_glLinkProgram, "glLinkProgram");
    ok = ok && loadProc(glad_glGetProgramiv, "glGetProgramiv");
    ok = ok && loadProc(glad_glGetProgramInfoLog, "glGetProgramInfoLog");
    ok = ok && loadProc(glad_glDeleteProgram, "glDeleteProgram");
    ok = ok && loadProc(glad_glUseProgram, "glUseProgram");

    ok = ok && loadProc(glad_glGetUniformLocation, "glGetUniformLocation");
    ok = ok && loadProc(glad_glUniformMatrix4fv, "glUniformMatrix4fv");
    ok = ok && loadProc(glad_glUniform3fv, "glUniform3fv");
    ok = ok && loadProc(glad_glUniform1f, "glUniform1f");
    ok = ok && loadProc(glad_glUniform1i, "glUniform1i");

    ok = ok && loadProc(glad_glEnable, "glEnable");
    ok = ok && loadProc(glad_glCullFace, "glCullFace");

    ok = ok && loadProc(glad_glViewport, "glViewport");
    ok = ok && loadProc(glad_glClearColor, "glClearColor");
    ok = ok && loadProc(glad_glClear, "glClear");

    ok = ok && loadProc(glad_glPolygonMode, "glPolygonMode");

    ok = ok && loadProc(glad_glDrawElements, "glDrawElements");
    ok = ok && loadProc(glad_glDrawArrays, "glDrawArrays");

    return ok ? 1 : 0;
}

