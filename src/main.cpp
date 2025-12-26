#include "mainwindow.h"
#include <qapplication.h>
#include <qtextcodec.h>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}