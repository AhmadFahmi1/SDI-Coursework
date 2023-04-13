#ifndef CARGOOWNERFORM_H
#define CARGOOWNERFORM_H
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QMessageBox>
#include <QSqlError>
#include <QWidget>
#include <QMainWindow>
#include "ui_CargoOwnerForm.h"

class CargoOwnerForm : public QMainWindow
{
    Q_OBJECT

public:
    explicit CargoOwnerForm(int cargoOwnerId, QWidget *parent = nullptr);

    ~CargoOwnerForm();

private slots:
    void on_addCargoButton_clicked();
    void on_createOrderButton_clicked();
    void on_payInvoiceButton_clicked();
    void on_editProfileButton_clicked();

private:
    Ui::CargoOwnerForm *ui;
    void populateCargoTable();
    void populateOrderTable();
    void populateInvoiceTable();

    int cargoOwnerId;
};

#endif // CARGOOWNERFORM_H
