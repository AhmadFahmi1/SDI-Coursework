#include "indexmenu.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    indexmenu w;
    w.show();
    return a.exec();
}
