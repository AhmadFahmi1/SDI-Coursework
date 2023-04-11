#ifndef ADDCARGODIALOG_H
#define ADDCARGODIALOG_H

#include <QDialog>

namespace Ui {
class AddCargoDialog;
}

class AddCargoDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddCargoDialog(QWidget *parent = nullptr);
    ~AddCargoDialog();

    QString getDimensions() const;
    double getWeight() const;
    QString getConditions() const;

private:
    Ui::AddCargoDialog *ui;
};

#endif // ADDCARGODIALOG_H
