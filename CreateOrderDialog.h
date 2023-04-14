#ifndef CREATEORDERDIALOG_H
#define CREATEORDERDIALOG_H

#include <QDialog>
#include "ui_CreateOrderDialog.h"

class CreateOrderDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CreateOrderDialog(QWidget *parent = nullptr);
    ~CreateOrderDialog();

    QString getSource() const;
    QString getDestination() const;
    QString getLorryType() const;
    double getShippingRate() const;

private slots:
    void on_submitButton_clicked();
    void updateShippingRate();

private:
    Ui::CreateOrderDialog *ui;
};

#endif // CREATEORDERDIALOG_H
