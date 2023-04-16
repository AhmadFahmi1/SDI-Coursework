#include "EditProfileDialog.h"
#include "ui_EditProfileDialog.h"
#include <QMessageBox>
#include <QSqlError>
#include <crypto++/sha.h>
#include <crypto++/hex.h>
#include <crypto++/filters.h>

EditProfileDialog::EditProfileDialog(int userId, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::EditProfileDialog),
    userId(userId)
{
    ui->setupUi(this);

    // Connect the Save and Cancel buttons to their respective slots
    connect(ui->saveButton, &QPushButton::clicked, this, &EditProfileDialog::onSaveButtonClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &EditProfileDialog::onCancelButtonClicked);
}

EditProfileDialog::~EditProfileDialog()
{
    delete ui;
}

QString EditProfileDialog::hashPassword(const QString &password) {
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

void EditProfileDialog::onSaveButtonClicked()
{
    QSqlQuery updateQuery;
    updateQuery.prepare("UPDATE users SET username = COALESCE(NULLIF(:username, ''), username),"
                        " email = COALESCE(NULLIF(:email, ''), email),"
                        " mobile_number = COALESCE(NULLIF(:mobile_number, ''), mobile_number),"
                        " home_address = COALESCE(NULLIF(:home_address, ''), home_address),"
                        " business_address = COALESCE(NULLIF(:business_address, ''), business_address),"
                        " password = COALESCE(NULLIF(:password, ''), password)"
                        " WHERE id = :user_id");
    updateQuery.bindValue(":username", ui->nameLineEdit->text());
    updateQuery.bindValue(":email", ui->emailLineEdit->text());
    updateQuery.bindValue(":mobile_number", ui->phoneLineEdit->text());
    updateQuery.bindValue(":home_address", ui->homeAddrLineEdit->text());
    updateQuery.bindValue(":business_address", ui->busAddrLineEdit->text());

    QString newPassword = ui->passwordLineEdit->text();
    if (!newPassword.isEmpty()) {
        updateQuery.bindValue(":password", hashPassword(newPassword));
    } else {
        updateQuery.bindValue(":password", "");
    }

    updateQuery.bindValue(":user_id", userId);

    if (updateQuery.exec()) {

        accept();
    } else {
        QMessageBox::critical(this, "Error", "Failed to save profile data: " + updateQuery.lastError().text());
    }
}

void EditProfileDialog::onCancelButtonClicked()
{
    // Close the dialog without saving changes
    reject();
}

