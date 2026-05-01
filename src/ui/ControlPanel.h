#pragma once

#include <QWidget>

class QColor;

class ControlPanel final : public QWidget {
    Q_OBJECT

public:
    explicit ControlPanel(QWidget* parent = nullptr);

signals:
    void modelColorChanged(const QColor& color);
    void wireframeModeChanged(bool enabled);
    void lightIntensityChanged(float intensity);
    void ambientColorChanged(const QColor& color);
    void requestOpenModel();

private:
    void setupUi();

    class QPushButton* m_openButton{nullptr};
    class QPushButton* m_colorButton{nullptr};
    class QCheckBox* m_wireframeCheck{nullptr};
    class QSlider* m_lightSlider{nullptr};
    class QPushButton* m_ambientButton{nullptr};
};
