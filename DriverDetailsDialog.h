#ifndef DRIVERDETAILSDIALOG_H
#define DRIVERDETAILSDIALOG_H

#include <QDialog>
#include <QVariantMap>

namespace Ui {
class DriverDetailsDialog;
}

struct DriverDetails {
    int NI_Number;
    QString Driving_License_ID;
    int lorry_reg_number;
    int lorry_dimension;
    int weight;
    int CPC;
};

class DriverDetailsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DriverDetailsDialog(int userId, QWidget *parent = nullptr);
    ~DriverDetailsDialog();

    DriverDetails getDriverDetails() const;
    void setDriverDetails(const QVariantMap &driverDetails);

private slots:
    void on_submitButton_clicked();

private:
    Ui::DriverDetailsDialog *ui;
    int userId;
};

#endif // DRIVERDETAILSDIALOG_H
