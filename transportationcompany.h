#ifndef TRANSPORTATIONCOMPANY_H
#define TRANSPORTATIONCOMPANY_H

#include <QWidget>

namespace Ui {
class TransportationCompany;
}

class TransportationCompany : public QWidget
{
    Q_OBJECT

public:
    explicit TransportationCompany(QWidget *parent = nullptr);
    ~TransportationCompany();

    QString getOrder() const;
    QString getCustomer() const;
    QString getDestination() const;

private slots:
//    void on_pushButton_clicked();
    void on_submitButton_clicked();

//    void on_pushButton_2_clicked();

private:
    Ui::TransportationCompany *ui;
};

#endif // TRANSPORTATIONCOMPANY_H
