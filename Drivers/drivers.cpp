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


drivers::drivers(QWidget *parent):

    ui(new Ui::drivers)
{
    ui->setupUi(this);
    new_user = new manageProfile;
}
drivers::~drivers()
{
    delete ui;

}

//#include "ui_drivers.h"

//class Drivers : public QMainWindow
//{
//  Q_OBJECT


//public:
//  Drivers(QWidget *parent = nullptr);

//private slots:
//  void on_manageProfile_clicked();

//  void on_ordersBtn_clicked();
  
//private:
//  Ui::drivers ui;
//  manageProfile*manageProfile;
//};

//Drivers::Drivers(QWidget *parent) : QMainWindow(parent)
//{
//  ui.setupUi(this);

//  // Connect the Manage Profile button to the on_manageProfile_clicked slot
//  connect(ui.manageProfile, &QPushButton::clicked, this, &Drivers::on_manageProfile_clicked);


//}

//void Drivers::on_manageProfile_clicked()
//{
//  // Implement the functionality here when the Manage Profile button is clicked
//  // For example, show a dialog to edit the driver's profile information
//  QDialog dialog(this);
//  dialog.setWindowTitle("Manage Profile");
//  // Add widgets to edit profile information here
//  dialog.exec();
//}


//void drivers::on_manageProfile_clicked()
//{
//    // That function connects to pages by click button
//    manageProfile show();

//}

void drivers::on_ordersBtn_clicked()
{
    Login conn;
    QSqlQueryModel * modal=new QSqlQueryModel();
    
    conn.connOpen();
    QSqlQuery* qry=new QSqlQuery(conn.signup);
    
    qry->prepare("select name from orders");
    
    qry->exec();
    modal->setQuery(*qry);
    ui->ordersList->setModel(modal);
    
    conn.connClose();
    qDebug() <<(modal->rowCount());
            
}
