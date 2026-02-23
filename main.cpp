#include "editwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    editwindow w;
    w.show();
    return a.exec();
}
