#ifndef EDITDRIVERSPROFILEDIALOG_H
#define EDITDRIVERSPROFILEDIALOG_H

#include <QDialog>
#include <QSqlQuery>

namespace Ui {
class EditDriversProfileDialog;
}

class EditDriversProfileDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditDriversProfileDialog(QWidget *parent = nullptr);
    ~EditDriversProfileDialog();

    QString hashPassword(const QString &password);

private slots:
//    void onSaveButtonClicked();
//    void onCancelButtonClicked();

    void on_saveButton_clicked();

    void on_cancelButton_clicked();

private:
    Ui::EditDriversProfileDialog *ui;
    int userId;
    QSqlQuery userData;
};

#endif // EDITDRIVERSPROFILEDIALOG_H
