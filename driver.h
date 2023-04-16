#ifndef DRIVER_H
#define DRIVER_H

#include <QMainWindow>
#include <QSqlDatabase> // Add this include
#include <QSqlTableModel>
#include <QStandardItemModel>
#include "DriverDetailsDialog.h"
#include <QSortFilterProxyModel>
#include <QCheckBox>

QT_BEGIN_NAMESPACE
namespace Ui { class Driver; }
QT_END_NAMESPACE

class Driver : public QMainWindow
{
    Q_OBJECT

public:
    explicit Driver(int userId, QWidget *parent = nullptr);
    ~Driver();

    // Add this line in the Driver class definition inside driver.h
    QSqlDatabase db;

private slots:
    void on_acceptButton_clicked();
    void on_rejectButton_clicked();
//    void on_userTypeComboBox_currentIndexChanged(const QString &text); // Add this line

    void on_logoutButton_clicked();

    void on_EditProfileButton_clicked();

private:
    Ui::Driver *ui;
    QSqlTableModel *ordersModel;
    QList<QCheckBox*> checkboxList;
    QStandardItemModel *checkboxModel;
    QSortFilterProxyModel *proxyModel;
    QString driverUsername;
    void updateCheckboxes();
};

#endif // DRIVER_H
