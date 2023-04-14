#include "manageProfile.h"
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QMessageBox>
#include <QRegExp>
#include <QtSql/QSqlError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegExpValidator>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>
#include <QUuid>
#include <crypto++/sha.h>
#include <crypto++/hex.h>
#include <crypto++/filters.h>
#include "ui_manageProfile.h"

manageProfile::manageProfile(QObject *parent)
    : QAbstractItemModel(parent)
    ,ui(new Ui::manageProfile)
{

        ui->setupUi(this);
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("/home/ntu-user/build-signuppage-Desktop-Debug/signup-db");

        if (!db.open()) {
            QMessageBox::critical(this, "Error", "Failed to open database");
            return;
        }

        QSqlQuery query;

        query.exec("CREATE TABLE IF NOT EXISTS users ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                   "user_type TEXT NOT NULL,"
                   "username TEXT NOT NULL,"
                   "email TEXT NOT NULL,"
                   "password TEXT NOT NULL,"
                   "token TEXT,"
                   "verified INTEGER DEFAULT 0,"
                   "customer_details TEXT,"
                   "home_address TEXT,"
                   "business_address TEXT,"
                   "mobile_number TEXT,"
                   "ni_number TEXT,"
                   "driving_license_id TEXT,"
                   "photograph BLOB,"
                   "lorry_type TEXT,"
                   "lorry_reg_number TEXT,"
                   "lorry_dimension TEXT,"
                   "lorry_weight TEXT,"
                   "driver_cpc_number TEXT,"
                   "company_details TEXT"
                   ")");




    manageProfile::~manageProfile();
    {
        delete ui;
    }

    QString manageProfile::hashPassword(const QString &password) {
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



    bool manageProfile::validatePassword(const QString &password) {
        // Minimum length: 8 characters
        if (password.length() < 8) {
            return false;
        }

        // At least one uppercase letter
        if (!password.contains(QRegExp("[A-Z]"))) {
            return false;
        }

        // At least one lowercase letter
        if (!password.contains(QRegExp("[a-z]"))) {
            return false;
        }

        // At least one digit
        if (!password.contains(QRegExp("\\d"))) {
            return false;
        }

        // At least one special character
        if (!password.contains(QRegExp("[@#$%&*]"))) {
            return false;
        }

        return true;
    }

    bool manageProfile::emailExists(const QString &email) {
        QSqlQuery query;
        query.prepare("SELECT COUNT(*) FROM users WHERE email = :email");
        query.bindValue(":email", email);

        if (!query.exec() || !query.next()) {
            qDebug() << "Email check failed: " << query.lastError().text();
            return false;
        }

        int count = query.value(0).toInt();
        return count > 0;
    }

}

QVariant manageProfile::headerData(int section, Qt::Orientation orientation, int role) const
{
    // FIXME: Implement me!
}

QModelIndex manageProfile::index(int row, int column, const QModelIndex &parent) const
{
    // FIXME: Implement me!
}

QModelIndex manageProfile::parent(const QModelIndex &index) const
{
    // FIXME: Implement me!
}

int manageProfile::rowCount(const QModelIndex &parent) const
{
    if (!parent.isValid())
        return 0;

    // FIXME: Implement me!
}

int manageProfile::columnCount(const QModelIndex &parent) const
{
    if (!parent.isValid())
        return 0;

    // FIXME: Implement me!
}

QVariant manageProfile::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    // FIXME: Implement me!
    return QVariant();
}
