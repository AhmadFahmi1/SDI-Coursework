#ifndef EDITPROFILEDIALOG_H
#define EDITPROFILEDIALOG_H

#include <QDialog>
#include <QSqlQuery>

namespace Ui {
class EditProfileDialog;
}

class EditProfileDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditProfileDialog(int userId, QWidget *parent = nullptr);
    ~EditProfileDialog();
    QString hashPassword(const QString &password);

private slots:
    void onSaveButtonClicked();
    void onCancelButtonClicked();

//signals:
//    void profileUpdated();

//    void on_saveButton_clicked();

private:
    Ui::EditProfileDialog *ui;
    int userId;
    QSqlQuery userData;
//    void loadProfileData();


};

#endif // EDITPROFILEDIALOG_H
