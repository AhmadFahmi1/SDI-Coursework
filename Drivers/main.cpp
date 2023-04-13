#include "drivers.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    drivers w;
    w.show();
    return a.exec();
}
