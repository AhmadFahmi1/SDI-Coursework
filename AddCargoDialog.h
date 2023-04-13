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

private slots:
    void on_submitButton_clicked();

private:
    Ui::AddCargoDialog *ui;
};
