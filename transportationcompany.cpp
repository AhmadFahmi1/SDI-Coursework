#include "transportationcompany.h"
#include <QMessageBox>
#include "invoice.h"
#include "indexmenu.h"
#include "ui_transportationcompany.h"

TransportationCompany::TransportationCompany(int userId,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TransportationCompany)
{
    ui->setupUi(this);
    setupDatabase();
    setupOrdersModel();

    connect(ui->assigndriverbutton, SIGNAL(clicked()), this, SLOT(onAssignDriverButtonClicked()));

}

TransportationCompany::~TransportationCompany()
{
    delete ui;
}

void TransportationCompany::onAssignDriverButtonClicked()
{
    QModelIndexList selectedIndexes = ui->currentordertableview->selectionModel()->selectedRows();

    if (selectedIndexes.isEmpty())
    {
        qDebug() << "No order selected";
        return;
    }

    int order_id = selectedIndexes.first().data().toInt();
    QString driver_username = assignOrderToDriver(order_id);

    // Open the invoice dialog
    Invoice invoiceDialog(order_id, this);
    invoiceDialog.exec();

    if (!driver_username.isEmpty())
    {
        QMessageBox::information(this, "Driver Assigned", QString("%1 has been assigned for this order").arg(driver_username));
    }
    else
    {
        QMessageBox::information(this, "No Driver Available", "No drivers available");
    }
}

void TransportationCompany::setupDatabase()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("../indexmenu/signup-db");

    if (!db.open())
    {
        qDebug() << "Error: Unable to open the database";
    }
}

QString TransportationCompany::assignOrderToDriver(int order_id)
{
    QSqlQuery findDriverQuery;
    findDriverQuery.prepare("SELECT * FROM users WHERE user_type = 'Driver' AND available = 1 LIMIT 1");
    findDriverQuery.exec();

    if (findDriverQuery.next()) // If there's an available driver
    {
        int driver_id = findDriverQuery.value(0).toInt(); // Get the driver's ID
        QString driver_username = findDriverQuery.value(2).toString(); // Get the driver's username

        // Set the driver as unavailable
        QSqlQuery setDriverUnavailable;
        setDriverUnavailable.prepare("UPDATE users SET available = 0 WHERE id = :driver_id");
        setDriverUnavailable.bindValue(":driver_id", driver_id);
        setDriverUnavailable.exec();

        // Assign the driver to the order
        QSqlQuery assignDriver;
        assignDriver.prepare("UPDATE orders SET cargo_owner_id = :driver_id WHERE id = :order_id");
        assignDriver.bindValue(":driver_id", driver_id);
        assignDriver.bindValue(":order_id", order_id);
        assignDriver.exec();

        // Update the order status
        QSqlQuery updateOrderStatus;
        updateOrderStatus.prepare("UPDATE orders SET status = 'Assigned' WHERE id = :order_id");
        updateOrderStatus.bindValue(":order_id", order_id);
        updateOrderStatus.exec();

        return driver_username;
    }
    else
    {
        // No available drivers found
        qDebug() << "No available drivers found";
        return QString();
    }
}



void TransportationCompany::setupOrdersModel()
{
    ordersModel = new QSqlQueryModel(this);
    QSqlQuery query("SELECT * FROM orders", db);

    ordersModel->setQuery(query);
    ordersModel->setHeaderData(0, Qt::Horizontal, "ID");
    ordersModel->setHeaderData(1, Qt::Horizontal, "Cargo Owner ID");
    ordersModel->setHeaderData(2, Qt::Horizontal, "Cargo ID");
    ordersModel->setHeaderData(3, Qt::Horizontal, "Source");
    ordersModel->setHeaderData(4, Qt::Horizontal, "Destination");
    ordersModel->setHeaderData(5, Qt::Horizontal, "Lorry Type");
    ordersModel->setHeaderData(6, Qt::Horizontal, "Status");
    ordersModel->setHeaderData(7, Qt::Horizontal, "Shipping Rate");
    ordersModel->setHeaderData(8, Qt::Horizontal, "Created At");
    ordersModel->setHeaderData(9, Qt::Horizontal, "Updated At");
    ordersModel->setHeaderData(10, Qt::Horizontal, "Driver's Username");

    ui->currentordertableview->setModel(ordersModel);

    // Hide the columns you don't want to display
    ui->currentordertableview->hideColumn(0); // Hide "ID"
    ui->currentordertableview->hideColumn(1); // Hide "Cargo Owner ID"
    ui->currentordertableview->hideColumn(2); // Hide "Cargo ID"
    ui->currentordertableview->hideColumn(9); // Hide "Updated At"
    ui->currentordertableview->hideColumn(10); // Hide "Driver's Username"

    ui->currentordertableview->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->currentordertableview->setSelectionMode(QAbstractItemView::SingleSelection);

}

void TransportationCompany::on_logoutbutton_clicked()
{
    this->close();
    indexmenu* indexx = new indexmenu();
    indexx->show();
}
