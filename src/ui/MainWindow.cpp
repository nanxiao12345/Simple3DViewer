#include "MainWindow.h"

#include <QAction>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>
#include <QWidget>

#include "render/ModelViewerWidget.h"
#include "ui/ControlPanel.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setupUi();
    setupMenu();
    setupConnections();
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUi() {
    auto* central = new QWidget(this);
    auto* layout = new QHBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    m_modelViewer = new ModelViewerWidget(central);
    m_controlPanel = new ControlPanel(central);
    m_controlPanel->setFixedWidth(320);

    layout->addWidget(m_modelViewer, 1);
    layout->addWidget(m_controlPanel, 0);

    setCentralWidget(central);
    statusBar()->showMessage("Ready");
}

void MainWindow::setupMenu() {
    auto* fileMenu = menuBar()->addMenu(tr("&File"));

    auto* openAction = new QAction(tr("&Open Model..."), this);
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::openModel);

    auto* exitAction = new QAction(tr("E&xit"), this);
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    fileMenu->addAction(openAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);
}

void MainWindow::setupConnections() {
    connect(m_controlPanel, &ControlPanel::modelColorChanged,
            m_modelViewer, &ModelViewerWidget::setModelColor);
    connect(m_controlPanel, &ControlPanel::wireframeModeChanged,
            m_modelViewer, &ModelViewerWidget::setWireframeMode);
    connect(m_controlPanel, &ControlPanel::lightIntensityChanged,
            m_modelViewer, &ModelViewerWidget::setLightIntensity);
    connect(m_controlPanel, &ControlPanel::ambientColorChanged,
            m_modelViewer, &ModelViewerWidget::setAmbientColor);
    connect(m_controlPanel, &ControlPanel::requestOpenModel,
            this, &MainWindow::openModel);
}

void MainWindow::openModel() {
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("Open Model"),
        QString(),
        tr("3D Models (*.obj *.fbx *.dae *.gltf *.glb);;All Files (*)"));

    if (filePath.isEmpty()) {
        return;
    }

    if (!m_modelViewer->loadModel(filePath)) {
        QMessageBox::warning(this, tr("Load Failed"), tr("Failed to load model."));
        statusBar()->showMessage("Load failed");
        return;
    }

    statusBar()->showMessage(QString("Loaded: %1").arg(filePath));
}
