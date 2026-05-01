#include "ControlPanel.h"

#include <QCheckBox>
#include <QColorDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QVBoxLayout>

ControlPanel::ControlPanel(QWidget* parent)
    : QWidget(parent) {
    setupUi();
}

void ControlPanel::setupUi() {
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(10);

    auto* title = new QLabel(tr("Controls"), this);
    QFont f = title->font();
    f.setPointSize(f.pointSize() + 2);
    f.setBold(true);
    title->setFont(f);
    root->addWidget(title);

    m_openButton = new QPushButton(tr("Open Model..."), this);
    connect(m_openButton, &QPushButton::clicked, this, &ControlPanel::requestOpenModel);
    root->addWidget(m_openButton);

    m_colorButton = new QPushButton(tr("Model Color..."), this);
    connect(m_colorButton, &QPushButton::clicked, this, [this]() {
        const QColor color = QColorDialog::getColor(Qt::white, this, tr("Select Model Color"));
        if (color.isValid()) emit modelColorChanged(color);
    });
    root->addWidget(m_colorButton);

    m_wireframeCheck = new QCheckBox(tr("Wireframe"), this);
    connect(m_wireframeCheck, &QCheckBox::toggled, this, &ControlPanel::wireframeModeChanged);
    root->addWidget(m_wireframeCheck);

    auto* lightLabel = new QLabel(tr("Light Intensity"), this);
    root->addWidget(lightLabel);

    m_lightSlider = new QSlider(Qt::Horizontal, this);
    m_lightSlider->setRange(0, 200);
    m_lightSlider->setValue(100);
    connect(m_lightSlider, &QSlider::valueChanged, this, [this](int v) {
        emit lightIntensityChanged(static_cast<float>(v) / 100.0f);
    });
    root->addWidget(m_lightSlider);

    m_ambientButton = new QPushButton(tr("Ambient Color..."), this);
    connect(m_ambientButton, &QPushButton::clicked, this, [this]() {
        const QColor color = QColorDialog::getColor(Qt::white, this, tr("Select Ambient Color"));
        if (color.isValid()) emit ambientColorChanged(color);
    });
    root->addWidget(m_ambientButton);

    root->addStretch(1);
}
