#include "AddCargoDialog.h"
#include "ui_AddCargoDialog.h"

AddCargoDialog::AddCargoDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AddCargoDialog)
{
    ui->setupUi(this);
}

AddCargoDialog::~AddCargoDialog()
{
    delete ui;
}

QString AddCargoDialog::getDimensions() const
{
    return ui->dimensionsLineEdit->text();
}

double AddCargoDialog::getWeight() const
{
    return ui->weightLineEdit->text().toDouble();
}

QString AddCargoDialog::getConditions() const
{
    return ui->conditionsLineEdit->text();
}

void AddCargoDialog::on_submitButton_clicked()
{
    accept();
}
