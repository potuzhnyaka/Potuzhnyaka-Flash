#include <QApplication>
#include "MainWindow.h"
#include <QIcon>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Potuzhnyaka Flash");
    app.setApplicationVersion("0.1.0");
    app.setOrganizationName("Potuzhnyaka");
    app.setOrganizationDomain("https://github.com");
    app.setWindowIcon(QIcon(":/icon.png"));
    MainWindow window;
    window.show();
    return app.exec();
}
