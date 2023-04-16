#ifndef TRANSPORTATIONCOMPANY_H
#define TRANSPORTATIONCOMPANY_H

#include <QDialog>
#include <QtSql>
#include <QSqlQueryModel>

namespace Ui {
class TransportationCompany;
}

class TransportationCompany : public QDialog
{
    Q_OBJECT

public:
    explicit TransportationCompany(int userId,QWidget *parent = nullptr);
    ~TransportationCompany();
private slots:
    void onAssignDriverButtonClicked();
    void on_logoutbutton_clicked();

private:
    Ui::TransportationCompany *ui;
    QSqlDatabase db;
    QSqlQueryModel *ordersModel;

    void setupDatabase();
    void setupOrdersModel();
    QString assignOrderToDriver(int order_id);
};

#endif // TRANSPORTATIONCOMPANY_H
