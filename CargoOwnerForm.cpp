#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QMessageBox>
#include "CargoOwnerForm.h"
#include "AddCargoDialog.h"
#include <QCloseEvent>
#include <QApplication>
#include "EditProfileDialog.h"
#include "ui_indexmenu.h"
#include "CreateOrderDialog.h"


#include <QDateTime>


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
    connect(ui->editProfileButton, &QPushButton::clicked, this, &CargoOwnerForm::on_editProfileButton_clicked);
}

CargoOwnerForm::~CargoOwnerForm()
{
    delete ui;
}




void CargoOwnerForm::on_editProfileButton_clicked()
{
    EditProfileDialog *editProfileDialog = new EditProfileDialog(cargoOwnerId, this);

    connect(editProfileDialog, &QDialog::finished, this, [this, editProfileDialog](int result) {
        QMessageBox msgBox(this);
        msgBox.setStandardButtons(QMessageBox::Ok);

        if (result == QDialog::Accepted) {
            // Show a message box if the details have been changed
            msgBox.setWindowTitle("Success");
            msgBox.setText("The details have been changed.");
        } else if (result == QDialog::Rejected) {
            // Handle the case when the user cancels the dialog
            msgBox.setWindowTitle("Canceled");
            msgBox.setText("No changes have been made to your profile.");
        } else {
            // Handle any other unexpected result (e.g., error)
            msgBox.setWindowTitle("Error");
            msgBox.setText("An unexpected error occurred while editing your profile.");
        }

        msgBox.exec(); // This will block until the user clicks "OK"
        editProfileDialog->deleteLater(); // Schedule the dialog for deletion
    });

    editProfileDialog->exec();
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
    CreateOrderDialog createOrderDialog(this);
    if (createOrderDialog.exec() == QDialog::Accepted) {
        QString source = createOrderDialog.getSource();
        QString destination = createOrderDialog.getDestination();
        QString lorryType = createOrderDialog.getLorryType();

        // Select the cargo to be shipped (you can modify this query to select the appropriate cargo)
        QSqlQuery cargoQuery;
        cargoQuery.prepare("SELECT id FROM cargo WHERE cargo_owner_id = :cargo_owner_id LIMIT 1");
        cargoQuery.bindValue(":cargo_owner_id", cargoOwnerId);

        int cargoId = -1;
        if (cargoQuery.exec()) {
            if (cargoQuery.next()) {
                cargoId = cargoQuery.value(0).toInt();
            }
        } else {
            QMessageBox::critical(this, "Error", "Failed to fetch cargo: " + cargoQuery.lastError().text());
            return;
        }

        if (cargoId == -1) {
            QMessageBox::critical(this, "Error", "No available cargo found for the selected cargo owner.");
            return;
        }

        // Calculate the shipping rate (replace this with your actual shipping rate calculation)
        double shippingRate = 100.0;

        // Insert the new order
        QSqlQuery insertQuery;
        insertQuery.prepare("INSERT INTO orders (cargo_owner_id, cargo_id, source, destination, lorry_type, status, shipping_rate, created_at, updated_at) VALUES (:cargo_owner_id, :cargo_id, :source, :destination, :lorry_type, :status, :shipping_rate, :created_at, :updated_at)");
        insertQuery.bindValue(":cargo_owner_id", cargoOwnerId);
        insertQuery.bindValue(":cargo_id", cargoId);
        insertQuery.bindValue(":source", source);
        insertQuery.bindValue(":destination", destination);
        insertQuery.bindValue(":lorry_type", lorryType);
        insertQuery.bindValue(":status", "Pending");
        insertQuery.bindValue(":shipping_rate", shippingRate);
        insertQuery.bindValue(":created_at", QDateTime::currentDateTime());
        insertQuery.bindValue(":updated_at", QDateTime::currentDateTime());

        if (!insertQuery.exec()) {
            QMessageBox::critical(this, "Error", "Failed to create order: " + insertQuery.lastError().text());
        } else {
            populateOrderTable();
        }
    }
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

