#include "editdriversprofiledialog.h"
#include "ui_editdriversprofiledialog.h"
#include <QMessageBox>
#include <QSqlError>
#include <crypto++/sha.h>
#include <crypto++/hex.h>
#include <crypto++/filters.h>

EditDriversProfileDialog::EditDriversProfileDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::EditDriversProfileDialog)
{
    ui->setupUi(this);
}

EditDriversProfileDialog::~EditDriversProfileDialog()
{
    delete ui;
}
QString EditDriversProfileDialog::hashPassword(const QString &password) {
    std::string hashedPassword;
    CryptoPP::SHA256 hash;
    CryptoPP::StringSource(password.toStdString(), true,
        new CryptoPP::HashFilter(hash,
            new CryptoPP::HexEncoder(
                new CryptoPP::StringSink(hashedPassword)
            )
        )
    );
    return QString::fromStdString(hashedPassword);
}

void EditDriversProfileDialog::on_saveButton_clicked() {
    QSqlQuery updateQuery;
    updateQuery.prepare("UPDATE users SET "
                        "username = COALESCE(NULLIF(:username, ''), username), "
                        "email = COALESCE(NULLIF(:email, ''), email), "
                        "mobile_number = COALESCE(NULLIF(:mobile_number, ''), mobile_number), "
                        "home_address = COALESCE(NULLIF(:home_address, ''), home_address), "
                        "business_address = COALESCE(NULLIF(:business_address, ''), business_address), "
                        "password = COALESCE(NULLIF(:password, ''), password), "
                        "\"NI Number\" = COALESCE(NULLIF(:ni_number, ''), \"NI Number\"), "
                        "\"Driving License ID\" = COALESCE(NULLIF(:driving_license_id, ''), \"Driving License ID\"), "
                        "\"lorry reg number\" = COALESCE(NULLIF(:lorry_reg_number, ''), \"lorry reg number\"), "
                        "lorry_dimension = COALESCE(NULLIF(:lorry_dimension, ''), lorry_dimension), "
                        "weight = COALESCE(NULLIF(:weight, ''), weight), "
                        "CPC = COALESCE(NULLIF(:cpc, ''), CPC) "
                        "WHERE id = :user_id");
    updateQuery.bindValue(":username", ui->nameLineEdit->text());
    updateQuery.bindValue(":email", ui->emailLineEdit->text());
    updateQuery.bindValue(":mobile_number", ui->phoneLineEdit->text());
    updateQuery.bindValue(":home_address", ui->homeAddrLineEdit->text());
    updateQuery.bindValue(":business_address", ui->busAddrLineEdit->text());

    QString newPassword = ui->passwordLineEdit->text();
    if (!newPassword.isEmpty()) {
        updateQuery.bindValue(":password", hashPassword(newPassword));
    } else {
        updateQuery.bindValue(":password", QVariant(QVariant::String));
    }

    updateQuery.bindValue(":ni_number", ui->NIlineEdit->text());
    updateQuery.bindValue(":driving_license_id", ui->drivinglicenselineEdit->text());
    updateQuery.bindValue(":lorry_reg_number", ui->lorryreglineEdit->text());
    updateQuery.bindValue(":lorry_dimension", ui->lorrydimensionlineEdit->text().toInt());
    updateQuery.bindValue(":weight", ui->weightlineEdit->text().toInt());
    updateQuery.bindValue(":cpc", ui->CPClineEdit->text());

    updateQuery.bindValue(":user_id", userId);

    if (updateQuery.exec()) {
        accept();
    } else {
        QMessageBox::critical(this, "Error", "Failed to save profile data: " + updateQuery.lastError().text());
    }
}





void EditDriversProfileDialog::on_cancelButton_clicked()
{
    reject();
}
