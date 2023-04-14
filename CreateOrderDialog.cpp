#include "CreateOrderDialog.h"

CreateOrderDialog::CreateOrderDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CreateOrderDialog)
{
    ui->setupUi(this);
    connect(ui->sourcecomboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &CreateOrderDialog::updateShippingRate);
    connect(ui->destinationcomboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &CreateOrderDialog::updateShippingRate);
    updateShippingRate();
}

CreateOrderDialog::~CreateOrderDialog()
{
    delete ui;
}

QString CreateOrderDialog::getSource() const
{
    return ui->sourcecomboBox->currentText();
}

QString CreateOrderDialog::getDestination() const
{
    return ui->destinationcomboBox->currentText();
}

QString CreateOrderDialog::getLorryType() const
{
    return ui->lorryTypeComboBox->currentText();
}

double CreateOrderDialog::getShippingRate() const
{
    return ui->shippingRateLabel->text().toDouble();
}

void CreateOrderDialog::on_submitButton_clicked()
{
    accept();
}

void CreateOrderDialog::updateShippingRate()
{
    QString source = ui->sourcecomboBox->currentText();
    QString destination = ui->destinationcomboBox->currentText();
    double shippingRate = 0.0;

    if (source == "Nottingham" && destination == "London")
    {
        shippingRate = 250.0;
    }
    else if (source == "London" && destination == "Nottingham")
    {
        shippingRate = 150.0;
    }
    else
    {
        shippingRate = 0.0;
    }

    ui->shippingRateLabel->setText(QString::number(shippingRate));
}
