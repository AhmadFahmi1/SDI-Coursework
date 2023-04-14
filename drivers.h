#ifndef DRIVERS_H
#define DRIVERS_H

#include <QMainWindow>
#include "manageProfile.h"
#include<QWidget>
#include "ui_drivers.h"

QT_BEGIN_NAMESPACE
namespace Ui { class drivers; }
QT_END_NAMESPACE

class drivers : public QMainWindow
{
    Q_OBJECT

public:
    explicit drivers(int driverID,QWidget *parent = nullptr);
    ~drivers();

private slots:
    void on_manageProfile_clicked();

    void on_ordersBtn_clicked();
    
    void on_pushButton_clicked();

private:
    Ui::drivers *ui;

    manageProfile *new_user;
};
#endif // DRIVERS_H
