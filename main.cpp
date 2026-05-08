#include <QApplication>

#include "mainwindowserver.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    MainWindowServer w;
    w.show();

    return QApplication::exec();
}
