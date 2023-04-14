#include "drivers.h"
#include "ui_drivers.h"
#include <QWidget>


drivers::drivers(QWidget *parent):

    ui(new Ui::drivers)
{
    ui->setupUi(this);
    new_user = new manageProfile;
}
drivers::~drivers()
{
    delete ui;

}

#include "ui_drivers.h"

class Drivers : public QMainWindow
{
  Q_OBJECT


public:
  Drivers(QWidget *parent = nullptr);

private slots:
  void on_manageProfile_clicked();

private:
  Ui::drivers ui;
  manageProfile*manageProfile;
};

Drivers::Drivers(QWidget *parent) : QMainWindow(parent)
{
  ui.setupUi(this);

  // Connect the Manage Profile button to the on_manageProfile_clicked slot
  connect(ui.manageProfile, &QPushButton::clicked, this, &Drivers::on_manageProfile_clicked);


}

void Drivers::on_manageProfile_clicked()
{
  // Implement the functionality here when the Manage Profile button is clicked
  // For example, show a dialog to edit the driver's profile information
  QDialog dialog(this);
  dialog.setWindowTitle("Manage Profile");
  // Add widgets to edit profile information here
  dialog.exec();
}


void drivers::on_manageProfile_clicked()
{
    // That function connects to pages by click button
    manageProfile show();

}
