#pragma once

#include <QMainWindow>

class ControlPanel;
class ModelViewerWidget;

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void openModel();

private:
    void setupUi();
    void setupConnections();
    void setupMenu();

    ModelViewerWidget* m_modelViewer{nullptr};
    ControlPanel* m_controlPanel{nullptr};
};
