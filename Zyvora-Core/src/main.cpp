#include "mainwindow.h"
#include <QApplication>
#include <QFont>
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("Zyvora Core");
    QApplication::setOrganizationName("Zyvora");
    QApplication::setApplicationVersion("1.0.0");
    app.setFont(QFont("Segoe UI", 10));
    MainWindow window;
    window.show();
    return app.exec();
}
