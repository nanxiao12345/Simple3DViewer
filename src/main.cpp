#include <QApplication>

#include "ui/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    MainWindow w;
    w.setWindowTitle("Simple3DViewer");
    w.resize(1280, 720);
    w.show();

    return app.exec();
}
