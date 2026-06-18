#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("File Encryptor");
    app.setOrganizationName("PKS");

    MainWindow window;
    window.show();

    return app.exec();
}
