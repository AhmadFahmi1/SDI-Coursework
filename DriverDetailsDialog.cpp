#include "DriverDetailsDialog.h"
#include "ui_DriverDetailsDialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

DriverDetailsDialog::DriverDetailsDialog(int userId, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DriverDetailsDialog),
    userId(userId)
{
    ui->setupUi(this);
}

DriverDetailsDialog::~DriverDetailsDialog()
{
    delete ui;
}


void DriverDetailsDialog::on_submitButton_clicked()
{
    QString niNumber = ui->niNumberLineEdit->text();
    QString drivingLicenseId = ui->drivingLicenseIdLineEdit->text();
    QString lorryRegNumber = ui->lorryRegNumberLineEdit->text();
    QString lorryDimension = ui->lorryDimensionLineEdit->text();
    QString weight = ui->weightLineEdit->text();
    QString cpc = ui->cpcLineEdit->text();

    QSqlQuery query;
    query.prepare("UPDATE users SET "
                  "\"NI Number\" = :niNumber, "
                  "\"Driving License ID\" = :drivingLicenseId, "
                  "\"lorry reg number\" = :lorryRegNumber, "
                  "\"lorry dimension\" = :lorryDimension, "
                  "weight = :weight, "
                  "CPC = :cpc "
                  "WHERE id = :userId");
    query.bindValue(":niNumber", niNumber);
    query.bindValue(":drivingLicenseId", drivingLicenseId);
    query.bindValue(":lorryRegNumber", lorryRegNumber);
    query.bindValue(":lorryDimension", lorryDimension);
    query.bindValue(":weight", weight);
    query.bindValue(":cpc", cpc);
    query.bindValue(":userId", userId);

    if (query.exec()) {
        QMessageBox::information(this, "Success", "Driver details submitted successfully.");
        accept();
    } else {
        QMessageBox::critical(this, "Error", "Failed to submit driver details: " + query.lastError().text());
    }
}
