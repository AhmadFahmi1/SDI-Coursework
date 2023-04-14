#include "transportationcompany.h"
#include "ui_transportationcompany.h"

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

TransportationCompany::TransportationCompany(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TransportationCompany)
{
    ui->setupUi(this);
}

TransportationCompany::~TransportationCompany()
{
    delete ui;
}


QString TransportationCompany::getOrder() const
{
    return ui->orderlNumberLine->text();
}
QString TransportationCompany::getCustomer() const
{
    return ui->CustomerNumberLine->text();
}
QString TransportationCompany::getDestination() const
{
    return ui->DestinationLine->text();
}

void TransportationCompany::on_submitButton_clicked()
{
    accept();
}

