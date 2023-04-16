#ifndef INDEXMENU_H
#define INDEXMENU_H

#include <QMainWindow>
#include "DriverDetailsDialog.h"

QT_BEGIN_NAMESPACE
namespace Ui { class indexmenu; }
QT_END_NAMESPACE

class indexmenu : public QMainWindow
{
    Q_OBJECT

public:
    indexmenu(QWidget *parent = nullptr);
    ~indexmenu();

        bool emailExists(const QString &email);

         QString hashPassword(const QString &password);

//public slots:
//    void on_driverDetailsDialog_accepted();


private slots:
    void on_signUpButton_clicked();

    void on_loginButton_clicked();

private:
    Ui::indexmenu *ui;
    DriverDetailsDialog *ddg;

    bool validatePassword(const QString &password);


};

#endif // INDEXMENU_H
