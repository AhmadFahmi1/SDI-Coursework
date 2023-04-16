#include "driver.h"
#include "ui_driver.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QMessageBox>
#include "indexmenu.h"
#include <QStandardItem>
#include <QCheckBox>
#include "editdriversprofiledialog.h"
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

    QSqlQuery usernameQuery;
        usernameQuery.prepare("SELECT username FROM users WHERE id = :userId");
        usernameQuery.bindValue(":userId", userId);
        if (usernameQuery.exec() && usernameQuery.next()) {
            driverUsername = usernameQuery.value(0).toString();
            qDebug()<<"username: " << driverUsername;
        } else {
            qDebug() << "Error fetching driver's username:" << usernameQuery.lastError().text();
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
    proxyModel->setFilterKeyColumn(ordersModel->fieldIndex("status"));
    proxyModel->setFilterFixedString("Pending");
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
            query.prepare("UPDATE orders SET status = 'Accepted', \"driver's username\" = :driver WHERE id = :id");
            query.bindValue(":id", orderId);
            query.bindValue(":driver", driverUsername);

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
    for (int row = 0; row < ordersModel->rowCount(); ++row) {
        QCheckBox *checkBox = checkboxList.at(row);
        if (checkBox->checkState() == Qt::Checked) {
            QModelIndex proxyIndex = proxyModel->index(row, ordersModel->fieldIndex("id"));
            QModelIndex sourceIndex = proxyModel->mapToSource(proxyIndex);
            int orderId = ordersModel->data(sourceIndex).toInt();
            query.prepare("UPDATE orders SET status = 'Rejected', \"driver's username\" = :driver WHERE id = :id");
            query.bindValue(":id", orderId);
            query.bindValue(":driver", driverUsername);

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

void Driver::on_logoutButton_clicked()
{
    this->close();
    indexmenu* indexx = new indexmenu();
    indexx->show();


}

void Driver::on_EditProfileButton_clicked()
{
    EditDriversProfileDialog *editProfileDialog = new EditDriversProfileDialog(this);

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
