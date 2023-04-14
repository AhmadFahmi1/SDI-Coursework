#ifndef DRIVERS_H
#define DRIVERS_H

#include <QMainWindow>
#include "manageProfile.h"
#include<QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class drivers; }
QT_END_NAMESPACE

class drivers : public QMainWindow
{
    Q_OBJECT

public:
    drivers(QWidget *parent = nullptr);
    ~drivers();

private slots:
    void on_manageProfile_clicked();

    void on_ordersBtn_clicked();
    
private:
    Ui::drivers *ui;

    manageProfile *new_user;
};
#endif // DRIVERS_H
