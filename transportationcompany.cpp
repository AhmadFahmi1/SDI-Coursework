#include "transportationcompany.h"
#include "ui_transportationcompany.h"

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
