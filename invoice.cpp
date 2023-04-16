#include "invoice.h"
#include "ui_invoice.h"
#include <QDebug>
#include <QSqlQuery>

Invoice::Invoice(int order_id, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Invoice),
    order_id(order_id)
{
    ui->setupUi(this);
    setupInvoiceModel();
}

Invoice::~Invoice()
{
    delete ui;
}

void Invoice::setupInvoiceModel()
{
    invoiceModel = new QSqlQueryModel(this);
    QSqlQuery query;

    query.prepare("SELECT source, destination, created_at, shipping_rate FROM orders WHERE id = :order_id");
    query.bindValue(":order_id", order_id);
    query.exec();

    if (query.next())
    {
        double shipping_rate = query.value(3).toDouble();
        double price = calculatePrice(shipping_rate);

        invoiceModel->setQuery(query);
        invoiceModel->setHeaderData(0, Qt::Horizontal, "Source");
        invoiceModel->setHeaderData(1, Qt::Horizontal, "Destination");
        invoiceModel->setHeaderData(2, Qt::Horizontal, "Created At");
        invoiceModel->setHeaderData(3, Qt::Horizontal, "Price");

        ui->tableView->setModel(invoiceModel);
        ui->tableView->setColumnWidth(0, 200);
        ui->tableView->setColumnWidth(1, 200);
        ui->tableView->setColumnWidth(2, 150);
        ui->tableView->setColumnWidth(3, 150);

        invoiceModel->setData(invoiceModel->index(0, 3), price);
    }
    else
    {
        qDebug() << "Error: Unable to fetch the order details";
    }
}

double Invoice::calculatePrice(double shipping_price)
{
    double cargo_price = 500;
    double price = (cargo_price + shipping_price) + ((cargo_price + shipping_price) * 0.1);
    return price;
}
