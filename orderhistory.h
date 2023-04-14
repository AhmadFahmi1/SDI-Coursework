#ifndef ORDERHISTORY_H
#define ORDERHISTORY_H

#include <QDialog>

namespace Ui {
class OrderHistory;
}

class OrderHistory : public QDialog
{
    Q_OBJECT

public:
    explicit OrderHistory(QWidget *parent = nullptr);
    ~OrderHistory();

private:
    Ui::OrderHistory *ui;
};

#endif // ORDERHISTORY_H
