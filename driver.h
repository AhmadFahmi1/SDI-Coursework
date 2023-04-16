#ifndef DRIVER_H
#define DRIVER_H

#include <QMainWindow>
#include <QSqlDatabase> // Add this include
#include <QSqlTableModel>
#include <QStandardItemModel>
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

private:
    Ui::Driver *ui;
    QSqlTableModel *ordersModel;
    QList<QCheckBox*> checkboxList;
    QStandardItemModel *checkboxModel;
    QSortFilterProxyModel *proxyModel;
    void updateCheckboxes();
};

#endif // DRIVER_H
