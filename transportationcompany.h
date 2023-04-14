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

private:
    Ui::TransportationCompany *ui;
};

#endif // TRANSPORTATIONCOMPANY_H
