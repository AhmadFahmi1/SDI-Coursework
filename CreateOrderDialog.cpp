#include "CreateOrderDialog.h"

CreateOrderDialog::CreateOrderDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CreateOrderDialog)
{
    ui->setupUi(this);
}

CreateOrderDialog::~CreateOrderDialog()
{
    delete ui;
}

QString CreateOrderDialog::getSource() const
{
    return ui->sourceLineEdit->text();
}

QString CreateOrderDialog::getDestination() const
{
    return ui->destinationLineEdit->text();
}

QString CreateOrderDialog::getLorryType() const
{
    return ui->lorryTypeComboBox->currentText();
}

void CreateOrderDialog::on_submitButton_clicked()
{
    accept();
}
