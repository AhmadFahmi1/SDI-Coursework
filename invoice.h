#ifndef INVOICE_H
#define INVOICE_H

#include <QDialog>
#include <QSqlQueryModel>

namespace Ui {
class Invoice;
}

class Invoice : public QDialog
{
    Q_OBJECT

public:
    explicit Invoice(int order_id, QWidget *parent = nullptr);
    ~Invoice();

private:
    Ui::Invoice *ui;
    int order_id;
    QSqlQueryModel *invoiceModel;

    void setupInvoiceModel();
    double calculatePrice(double shipping_price);
};

#endif // INVOICE_H
