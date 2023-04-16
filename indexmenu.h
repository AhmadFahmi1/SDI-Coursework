#ifndef INDEXMENU_H
#define INDEXMENU_H

#include <QMainWindow>
#include "DriverDetailsDialog.h"
#include <QVariantMap>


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

    typedef QVariantMap DriverDetails;

    void setDriverDetails(const DriverDetails &details);

private slots:
    void on_signUpButton_clicked();
    void on_loginButton_clicked();
    void on_userTypeComboBox_currentIndexChanged(const QString &text);

private:
    Ui::indexmenu *ui;
    DriverDetailsDialog *ddg;
    QDialog *driverDetailsDialog;
    int m_userId;
    bool m_driverDetailsDialogShown;
    DriverDetails m_driverDetails;

    bool validatePassword(const QString &password);
};

#endif // INDEXMENU_H
