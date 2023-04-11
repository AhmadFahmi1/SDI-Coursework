#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QMessageBox>
#include "CargoOwnerForm.h"
#include "AddCargoDialog.h"
#include <QCloseEvent>
#include <QApplication>
#include "ui_indexmenu.h"



CargoOwnerForm::CargoOwnerForm(int cargoOwnerId, QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::CargoOwnerForm),
    cargoOwnerId(cargoOwnerId)
{
    ui->setupUi(this);
    this->cargoOwnerId = cargoOwnerId;
    QSqlQuery query;

    query.exec("CREATE TABLE IF NOT EXISTS cargo ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "cargo_owner_id INTEGER NOT NULL,"
               "dimensions TEXT,"
               "weight REAL,"
               "conditions TEXT,"
               "FOREIGN KEY(cargo_owner_id) REFERENCES users(id)"
               ")");


    // Connect buttons to their respective slots
    connect(ui->addCargoButton, &QPushButton::clicked, this, &CargoOwnerForm::on_addCargoButton_clicked);
    connect(ui->createOrderButton, &QPushButton::clicked, this, &CargoOwnerForm::on_createOrderButton_clicked);
    connect(ui->payInvoiceButton, &QPushButton::clicked, this, &CargoOwnerForm::on_payInvoiceButton_clicked);
}

CargoOwnerForm::~CargoOwnerForm()
{
    delete ui;
}


void CargoOwnerForm::on_addCargoButton_clicked()
{
    AddCargoDialog addCargoDialog(this);
    if (addCargoDialog.exec() == QDialog::Accepted) {
        QString dimensions = addCargoDialog.getDimensions();
        double weight = addCargoDialog.getWeight();
        QString conditions = addCargoDialog.getConditions();

        QSqlDatabase db = QSqlDatabase::database("qt_sql_default_connection");

//        QSqlQuery query(db);
        QSqlQuery insertQuery;
        insertQuery.prepare("INSERT INTO cargo (cargo_owner_id, dimensions, weight, conditions) VALUES (:cargo_owner_id, :dimensions, :weight, :conditions)");
        insertQuery.bindValue(":cargo_owner_id", cargoOwnerId);
        insertQuery.bindValue(":dimensions", dimensions);
        insertQuery.bindValue(":weight", weight);
        insertQuery.bindValue(":conditions", conditions);
        if (!insertQuery.exec()) {
            // Handle the error
            QMessageBox::critical(this, "Error", "Failed to add cargo: " + insertQuery.lastError().text());
        } else {
            // Refresh the cargo table view
            populateCargoTable();
        }
    }
}



void CargoOwnerForm::on_createOrderButton_clicked()
{
    // Implement the functionality for creating an order
}

void CargoOwnerForm::on_payInvoiceButton_clicked()
{
    // Implement the functionality for paying an invoice
}
// Other functions to populate and handle the table views can be added here
// For example:
void CargoOwnerForm::populateCargoTable()
{
    // Retrieve the cargo data from the database and populate the table view
}

void CargoOwnerForm::populateOrderTable()
{
    // Retrieve the order data from the database and populate the table view
}

void CargoOwnerForm::populateInvoiceTable()
{
    // Retrieve the invoice data from the database and populate the table view
}

