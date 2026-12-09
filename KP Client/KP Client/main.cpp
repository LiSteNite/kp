#include "KPClient.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    KPClient window;
    window.show();
    return app.exec();
}
