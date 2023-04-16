#include "driver.h"
#include "ui_driver.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QMessageBox>
#include <QStandardItem>
#include <QCheckBox>
#include <QDebug>

Driver::Driver(int userId, QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::Driver)
{
    ui->setupUi(this);

    connect(ui->acceptButton, &QPushButton::clicked, this, &Driver::on_acceptButton_clicked);
    connect(ui->rejectButton, &QPushButton::clicked, this, &Driver::on_rejectButton_clicked);

    QString connectionName = QString("driver_%1_connection").arg(userId);

    if (QSqlDatabase::contains(connectionName)) {
        QSqlDatabase::removeDatabase(connectionName);
    }

    db = QSqlDatabase::addDatabase("QSQLITE", connectionName);
    db.setDatabaseName("../indexmenu/signup-db");
    if (!db.open()) {
        QMessageBox::critical(this, "Error", "Failed to connect to the database: " + db.lastError().text());
        return;
    }

    ordersModel = new QSqlTableModel(this, db);
    ordersModel->setTable("orders");
    ordersModel->select();

    if (ordersModel->lastError().isValid()) {
        qDebug() << "Error while selecting data from orders table:" << ordersModel->lastError().text();
    } else {
        qDebug() << "Data successfully loaded from orders table.";
    }

    proxyModel = new QSortFilterProxyModel(this);
    proxyModel->setSourceModel(ordersModel);
    ui->currentOrders->setModel(proxyModel);

    for (int row = 0; row < ordersModel->rowCount(); ++row) {
        QModelIndex index = proxyModel->index(row, 0);
        QCheckBox *checkBox = new QCheckBox();
        ui->currentOrders->setIndexWidget(index, checkBox);
        checkboxList.append(checkBox);
    }
    qDebug() << "Checkbox list size:" << checkboxList.size();

    connect(ordersModel, &QSqlTableModel::rowsInserted, this, &Driver::updateCheckboxes);
}

Driver::~Driver()
{
    delete ui;
}
void Driver::updateCheckboxes()
{
    // Remove all existing checkboxes
    checkboxList.clear();

    // Create new checkboxes and add them to the list
    for (int row = 0; row < ordersModel->rowCount(); ++row) {
        QModelIndex index = proxyModel->index(row, 0);
        QCheckBox *checkBox = new QCheckBox();
        ui->currentOrders->setIndexWidget(index, checkBox);
        checkboxList.append(checkBox);
    }
    qDebug() << "Checkbox list size:" << checkboxList.size();
}


void Driver::on_acceptButton_clicked()
{
    qDebug() << "Accept button clicked";
    QSqlQuery query(db);
    for (int row = 0; row < ordersModel->rowCount(); ++row) {
        QCheckBox *checkBox = checkboxList.at(row);
        if (checkBox->checkState() == Qt::Checked) {
            QModelIndex proxyIndex = proxyModel->index(row, ordersModel->fieldIndex("id"));
            QModelIndex sourceIndex = proxyModel->mapToSource(proxyIndex);
            int orderId = ordersModel->data(sourceIndex).toInt();
            query.prepare("UPDATE orders SET status = 'Accepted' WHERE id = :id");
            query.bindValue(":id", orderId);
            if (query.exec()) {
                qDebug() << "Accepted order with id" << orderId;
            } else {
                qDebug() << "Error accepting order with id" << orderId << ":" << query.lastError().text();
            }
        }
    }
    ordersModel->select();
    updateCheckboxes();
}


void Driver::on_rejectButton_clicked()
{
    qDebug() << "Reject button clicked";
    QSqlQuery query(db);
    for (int row = 0; row < checkboxModel->rowCount(); ++row) {
        QStandardItem *item = checkboxModel->item(row, 0);
        if (item->checkState() == Qt::Checked) {
            QModelIndex proxyIndex = proxyModel->index(row, ordersModel->fieldIndex("id"));
            QModelIndex sourceIndex = proxyModel->mapToSource(proxyIndex);
            int orderId = ordersModel->data(sourceIndex).toInt();
            qDebug() << "Preparing to reject order with id" << orderId; // Add this debug message
            query.prepare("UPDATE orders SET status = 'Rejected' WHERE id = :id");
            query.bindValue(":id", orderId);
            if (query.exec()) {
                qDebug() << "Rejected order with id" << orderId;
            } else {
                qDebug() << "Error rejecting order with id" << orderId << ":" << query.lastError().text();
            }
        }
    }
    ordersModel->select();
    updateCheckboxes();
}
