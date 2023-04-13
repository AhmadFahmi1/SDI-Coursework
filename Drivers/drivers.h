#ifndef DRIVERS_H
#define DRIVERS_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class drivers; }
QT_END_NAMESPACE

class drivers : public QMainWindow
{
    Q_OBJECT

public:
    drivers(QWidget *parent = nullptr);
    ~drivers();

private:
    Ui::drivers *ui;
};
#endif // DRIVERS_H
