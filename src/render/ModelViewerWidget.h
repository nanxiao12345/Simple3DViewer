#pragma once

#include <memory>

#include <QColor>
#include <QOpenGLWidget>

#include <glm/glm.hpp>

class QOpenGLFunctions;
class Camera;
class Grid;
class Model;
class Shader;

class ModelViewerWidget final : public QOpenGLWidget {
    Q_OBJECT

public:
    explicit ModelViewerWidget(QWidget* parent = nullptr);
    ~ModelViewerWidget() override;

    bool loadModel(const QString& filePath);

public slots:
    void setModelColor(const QColor& color);
    void setWireframeMode(bool enabled);
    void setLightIntensity(float intensity);
    void setAmbientColor(const QColor& color);

protected:
    void initializeGL() override;
    void resizeGL(int width, int height) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    void ensureGlResources();
    void setupShaders();
    void frameModel();

    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<Shader> m_modelShader;
    std::unique_ptr<Shader> m_gridShader;
    std::unique_ptr<Model> m_currentModel;
    std::unique_ptr<Grid> m_grid;

    bool m_glReady{false};

    glm::vec3 m_modelColor{1.0f, 1.0f, 1.0f};
    float m_lightIntensity{1.0f};
    glm::vec3 m_ambientColor{0.12f, 0.12f, 0.12f};
    bool m_wireframeMode{false};

    QPoint m_lastMousePos;
    bool m_leftButtonPressed{false};
    bool m_rightButtonPressed{false};
};
