#include "orderhistory.h"
#include "ui_orderhistory.h"

OrderHistory::OrderHistory(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::OrderHistory)
{
    ui->setupUi(this);
}

OrderHistory::~OrderHistory()
{
    delete ui;
}
