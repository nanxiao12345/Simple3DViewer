#include "ModelViewerWidget.h"

#include <QMouseEvent>
#include <QWheelEvent>

#include <glm/gtc/matrix_transform.hpp>

#include "model/Model.h"
#include "render/Camera.h"
#include "render/Grid.h"
#include "render/Shader.h"
#include "third_party/glad/include/glad/glad.h"

namespace {
glm::vec3 qColorToVec3(const QColor& c) {
    return {c.redF(), c.greenF(), c.blueF()};
}

const char* kModelVert = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProj;

out vec3 vNormal;
out vec3 vWorldPos;

void main() {
    vec4 world = uModel * vec4(aPos, 1.0);
    vWorldPos = world.xyz;
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
    gl_Position = uProj * uView * world;
}
)";

const char* kModelFrag = R"(
#version 330 core
in vec3 vNormal;
in vec3 vWorldPos;

uniform vec3 uColor;
uniform vec3 uViewPos;
uniform float uLightIntensity;
uniform vec3 uAmbientColor;

out vec4 FragColor;

void main() {
    vec3 n = normalize(vNormal);
    vec3 lightDir = normalize(vec3(0.4, 1.0, 0.6));

    float diff = max(dot(n, lightDir), 0.0);
    vec3 diffuse = diff * uLightIntensity * vec3(1.0);

    vec3 ambient = uAmbientColor;

    vec3 color = uColor * (ambient + diffuse);
    FragColor = vec4(color, 1.0);
}
)";

const char* kGridVert = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;

uniform mat4 uView;
uniform mat4 uProj;

out vec3 vColor;

void main() {
    vColor = aColor;
    gl_Position = uProj * uView * vec4(aPos, 1.0);
}
)";

const char* kGridFrag = R"(
#version 330 core
in vec3 vColor;
out vec4 FragColor;
void main() {
    FragColor = vec4(vColor, 1.0);
}
)";
}

ModelViewerWidget::ModelViewerWidget(QWidget* parent)
    : QOpenGLWidget(parent),
      m_camera(std::make_unique<Camera>()),
      m_currentModel(std::make_unique<Model>()) {
    setFocusPolicy(Qt::StrongFocus);
}

ModelViewerWidget::~ModelViewerWidget() = default;

bool ModelViewerWidget::loadModel(const QString& filePath) {
    makeCurrent();
    ensureGlResources();
    std::string err;
    const bool ok = m_currentModel->loadModel(filePath.toStdString(), &err);
    if (ok) {
        frameModel();
        update();
    }
    doneCurrent();
    return ok;
}

void ModelViewerWidget::setModelColor(const QColor& color) {
    m_modelColor = qColorToVec3(color);
    update();
}

void ModelViewerWidget::setWireframeMode(bool enabled) {
    m_wireframeMode = enabled;
    update();
}

void ModelViewerWidget::setLightIntensity(float intensity) {
    m_lightIntensity = intensity;
    update();
}

void ModelViewerWidget::setAmbientColor(const QColor& color) {
    m_ambientColor = qColorToVec3(color);
    update();
}

void ModelViewerWidget::initializeGL() {
    ensureGlResources();
}

void ModelViewerWidget::resizeGL(int width, int height) {
    m_camera->setViewport(width, height);
}

void ModelViewerWidget::paintGL() {
    if (!m_glReady) {
        return;
    }

    glViewport(0, 0, width(), height());
    glClearColor(0.08f, 0.09f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (m_wireframeMode) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    } else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

    const glm::mat4 view = m_camera->getViewMatrix();
    const glm::mat4 proj = m_camera->getProjectionMatrix();

    // Grid
    if (m_gridShader && m_grid) {
        m_gridShader->use();
        m_gridShader->setMat4("uView", view);
        m_gridShader->setMat4("uProj", proj);
        m_grid->draw(*m_gridShader, proj * view);
    }

    // Model
    if (m_modelShader && m_currentModel) {
        m_modelShader->use();
        m_modelShader->setMat4("uModel", glm::mat4(1.0f));
        m_modelShader->setMat4("uView", view);
        m_modelShader->setMat4("uProj", proj);
        m_modelShader->setVec3("uColor", m_modelColor);
        m_modelShader->setVec3("uViewPos", m_camera->getPosition());
        m_modelShader->setFloat("uLightIntensity", m_lightIntensity);
        m_modelShader->setVec3("uAmbientColor", m_ambientColor);

        m_currentModel->draw(*m_modelShader);
    }

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void ModelViewerWidget::mousePressEvent(QMouseEvent* event) {
    m_lastMousePos = event->pos();
    if (event->button() == Qt::LeftButton) m_leftButtonPressed = true;
    if (event->button() == Qt::RightButton || event->button() == Qt::MiddleButton) m_rightButtonPressed = true;
}

void ModelViewerWidget::mouseMoveEvent(QMouseEvent* event) {
    const QPoint delta = event->pos() - m_lastMousePos;
    m_lastMousePos = event->pos();

    if (m_leftButtonPressed) {
        m_camera->processRotate(static_cast<float>(delta.x()), static_cast<float>(delta.y()));
        update();
    } else if (m_rightButtonPressed) {
        m_camera->processPan(static_cast<float>(delta.x()), static_cast<float>(delta.y()));
        update();
    }
}

void ModelViewerWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) m_leftButtonPressed = false;
    if (event->button() == Qt::RightButton || event->button() == Qt::MiddleButton) m_rightButtonPressed = false;
}

void ModelViewerWidget::wheelEvent(QWheelEvent* event) {
    const QPoint numDegrees = event->angleDelta() / 8;
    const float steps = static_cast<float>(numDegrees.y()) / 15.0f;
    if (steps != 0.0f) {
        m_camera->processZoom(steps);
        update();
    }
}

void ModelViewerWidget::ensureGlResources() {
    if (m_glReady) {
        return;
    }

    if (!gladLoadGL()) {
        qFatal("Failed to initialize GLAD");
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    if (!m_modelShader) m_modelShader = std::make_unique<Shader>();
    if (!m_gridShader) m_gridShader = std::make_unique<Shader>();
    if (!m_grid) m_grid = std::make_unique<Grid>();

    setupShaders();
    m_glReady = true;
}

void ModelViewerWidget::setupShaders() {
    std::string log;

    if (!m_modelShader->loadFromSource(kModelVert, kModelFrag, &log)) {
        qFatal("Model shader error: %s", log.c_str());
    }
    if (!m_gridShader->loadFromSource(kGridVert, kGridFrag, &log)) {
        qFatal("Grid shader error: %s", log.c_str());
    }
}

void ModelViewerWidget::frameModel() {
    // Basic framing: move camera target to model center and set distance proportional to radius.
    const glm::vec3 center = m_currentModel->getCenter();
    const float r = m_currentModel->getRadius();

    // Recreate camera with default angles but new distance/target.
    m_camera = std::make_unique<Camera>();
    m_camera->setViewport(width(), height());

    // Pan to center by moving target.
    // (We keep this simple: camera starts looking at origin; shift target by offset.)
    // We'll approximate by panning in world space via direct internal state is not exposed.
    // For now, we just rely on model being centered around origin in many cases.
    (void)center;
    (void)r;
}
