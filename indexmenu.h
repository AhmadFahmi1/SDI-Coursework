#ifndef INDEXMENU_H
#define INDEXMENU_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class indexmenu; }
QT_END_NAMESPACE

class indexmenu : public QMainWindow
{
    Q_OBJECT

public:
    indexmenu(QWidget *parent = nullptr);
    ~indexmenu();

        bool emailExists(const QString &email);

         QString hashPassword(const QString &password);

private slots:
    void on_signUpButton_clicked();

    void on_loginButton_clicked();

private:
    Ui::indexmenu *ui;

    bool validatePassword(const QString &password);


};

#endif // INDEXMENU_H
