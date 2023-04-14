#include "drivers.h"
#include "ui_drivers.h"
#include <QWidget>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QMessageBox>
#include <QRegExp>
#include <QtSql/QSqlQueryModel>
#include <QtSql/QSqlError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegExpValidator>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>
#include <QUuid>
#include <crypto++/sha.h>
#include <crypto++/hex.h>
#include <crypto++/filters.h>
#include <QMessageBox>
#include "CargoOwnerForm.h"
#include "AddCargoDialog.h"
#include <QCloseEvent>
#include <QApplication>
#include "EditProfileDialog.h"
#include "ui_indexmenu.h"

drivers::drivers( int driverID,QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::drivers),
  driverID(driverID)
{
    ui->setupUi(this);
    new_user = new manageProfile;

    QSqlQuery query;

    query.exec("CREATE TABLE IF NOT EXISTS drivers ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "driver_id INTEGER NOT NULL,"
               "name TEXT,");


}
drivers::~drivers()
{
    delete ui;

}



void drivers::on_ordersBtn_clicked()
{
//    Login conn;
//    QSqlQueryModel * modal=new QSqlQueryModel();
    
//    conn.connOpen();
//    QSqlQuery* qry=new QSqlQuery(conn.signup);
    
//    qry->prepare("select name from orders");
    
//    qry->exec();
//    modal->setQuery(*qry);
//    ui->ordersList->setModel(modal);
    
//    conn.connClose();
//    qDebug() <<(modal->rowCount());
            
}



void drivers::on_manageProfile_clicked()
{
    EditProfileDialog *editProfileDialog = new EditProfileDialog(driverID, this);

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
