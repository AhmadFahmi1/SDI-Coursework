#ifndef DRIVERDETAILSDIALOG_H
#define DRIVERDETAILSDIALOG_H
#include <QSqlError>
#include <QDialog>

namespace Ui {
class DriverDetailsDialog;
}

class DriverDetailsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DriverDetailsDialog(int userId, QWidget *parent = nullptr);
    ~DriverDetailsDialog();

private slots:
    void on_submitButton_clicked();

private:
    Ui::DriverDetailsDialog *ui;
    int userId;
};

#endif // DRIVERDETAILSDIALOG_H
