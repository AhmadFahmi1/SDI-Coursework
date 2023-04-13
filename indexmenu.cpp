#include "indexmenu.h"
#include "ui_indexmenu.h"
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QMessageBox>
#include <QRegExp>
#include <QtSql/QSqlError>
#include <QJsonDocument>
#include <QJsonObject>
#include <iostream>
#include <QRegExpValidator>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>
#include <QUuid>
#include <crypto++/sha.h>
#include <crypto++/hex.h>
#include <crypto++/filters.h>
#include "CargoOwnerForm.h"
#include <QCoreApplication>
#include <QSqlDatabase>
#include <QSqlError>
#include <QDir>
#include <QCoreApplication>



indexmenu::indexmenu(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::indexmenu)
{
    ui->setupUi(this);
//    QString appDir = QCoreApplication::applicationDirPath();
//    QString dbPath = appDir + "/indexmenu/signup-db";


//    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
//    db.setDatabaseName(":/signup-db");

//    QString appDir = QCoreApplication::applicationDirPath();
//    QString writableDbPath = appDir + "/signup-db";

//    // Copy the database file from the resource to a writable location
//    QFile::copy(":../signup-db", writableDbPath);

//    // Make sure the file is writable
//    QFile::setPermissions(writableDbPath, QFile::ReadOwner | QFile::WriteOwner);

    // Set the database name and open the connection
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("../indexmenu/signup-db");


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


}

indexmenu::~indexmenu()
{
    delete ui;
}

QString indexmenu::hashPassword(const QString &password) {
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



bool indexmenu::validatePassword(const QString &password) {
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

bool indexmenu::emailExists(const QString &email) {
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


void indexmenu::on_signUpButton_clicked()
{
    QString username = ui->usernameLineEdit->text();
    QString email = ui->emailLineEdit->text();
    QString password = ui->passwordLineEdit->text();
    QString retypePassword = ui->retypePasswordLineEdit->text();
    QString userType = ui->userTypeComboBox->currentText();
    QString home_address = ui->homeAddressLineEdit->text();
    QString business_address = ui->businessAddressLineEdit->text();
    QString mobile_number = ui->mobileNumberLineEdit->text();

    // Validate phone number
//    QRegExp phoneRegex("\\+?\\d{1,3}?[-.\\s]?\\(?\\d{1,4}?\\)?[-.\\s]?\\d{1,4}[-.\\s]?\\d{1,4}[-.\\s]?\\d{1,9}([-.\\s]?\\d{1,9})?");
//    if (!phoneRegex.exactMatch(mobile_number)) {
//        QMessageBox::warning(this, "Invalid phone number", "Please enter a valid phone number.");
//        return;
//    }


    // Validate email format
    QRegExp emailRegex("\\b[A-Z0-9._%+-]+@[A-Z0-9.-]+\\.[A-Z]{2,}\\b", Qt::CaseInsensitive);
    QRegExpValidator emailValidator(emailRegex, this);

    if (!QSqlDatabase::database().isOpen()) {
            qDebug() << "Database connection not open";
            QMessageBox::critical(this, "Error", "Failed to create user");
            return;
    }

    int emailPos = 0;
    if (emailValidator.validate(email, emailPos) != QValidator::Acceptable) {
        QMessageBox::warning(this, "Invalid email", "Please enter a valid email address.");
        return;
    }

    if (emailExists(email)) {
        QMessageBox::warning(this, "Email already exists", "The provided email address is already registered.");
        return;
    }

    // Validate user type
    if (userType.isEmpty()) {
        QMessageBox::warning(this, "Invalid user type", "Please select a user type.");
        return;
    }
    QString encryptedPassword = hashPassword(password);



    // Check if password and retype password match
    if (password != retypePassword) {
        QMessageBox::warning(this, "Passwords don't match", "Please make sure the passwords match.");
        return;
    }

    // Validate password strength
    if (!validatePassword(password)) {
        QMessageBox::warning(this, "Weak password", "Your password must have at least 8 characters, "
                                                    "including at least one uppercase letter, one lowercase letter, "
                                                    "one digit, and one special character (@, #, $, %, &, *).");
        return;
    }

    QString token = QUuid::createUuid().toString().remove('{').remove('}');
    // Insert user data into database
    QSqlQuery insertQuery;
    insertQuery.prepare("INSERT INTO users (user_type, username, email, password, token, verified, "
                        "customer_details, home_address, business_address, mobile_number, "
                        "ni_number, driving_license_id, photograph, lorry_type, lorry_reg_number, "
                        "lorry_dimension, lorry_weight, driver_cpc_number, company_details) "
                        "VALUES (:userType, :username, :email, :password, :token, :verified, "
                        ":customer_details, :home_address, :business_address, :mobile_number, "
                        ":ni_number, :driving_license_id, :photograph, :lorry_type, :lorry_reg_number, "
                        ":lorry_dimension, :lorry_weight, :driver_cpc_number, :company_details)");

    insertQuery.bindValue(":username", username);
    insertQuery.bindValue(":email", email);
    insertQuery.bindValue(":password", encryptedPassword); // Use encrypted password
    insertQuery.bindValue(":userType", userType);
    insertQuery.bindValue(":mobile_number", mobile_number);
    insertQuery.bindValue(":token", token);
    insertQuery.bindValue(":home_address", home_address);
    insertQuery.bindValue(":business_address", business_address);



    if (!insertQuery.exec()) {
        qDebug() << "Insertion failed: " << insertQuery.lastError().text();
        QMessageBox::critical(this, "Error", "Failed to create user");
        return;
    }

    // Send email verification
    QNetworkAccessManager *manager = new QNetworkAccessManager(this);
    QNetworkRequest request(QUrl("http://localhost:3000/sendEmailVerification"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // Get the user ID
    int userId = insertQuery.lastInsertId().toInt();

    // Generate a unique token
//    QString token = QUuid::createUuid().toString();

    // Create a JSON object with the email, user ID, and token
    QJsonObject json;
    json["email"] = email;
    json["userId"] = userId;
    json["token"] = token;
    QByteArray data = QJsonDocument(json).toJson(QJsonDocument::Compact);

    QNetworkReply *reply = manager->post(request, data);
    connect(reply, &QNetworkReply::finished, this, [=]() {
        if (reply->error() == QNetworkReply::NoError) {
            QMessageBox::information(this, "Sign-up successful", "Please check your email to verify your account");
            ui->usernameLineEdit->clear();
            ui->emailLineEdit->clear();
            ui->passwordLineEdit->clear();
            ui->retypePasswordLineEdit->clear();
        } else {
            QMessageBox::warning(this, "Failed to send email verification", reply->errorString());
            qDebug() << reply->errorString();
        }

        reply->deleteLater();
    });
}


void indexmenu::on_loginButton_clicked()
{
    QString email = ui->emailLineEdit_2->text();
    QString password = ui->passwordLineEdit_2->text();
    QString hashedPassword = hashPassword(password);
    // Query database for user with given email and password
    QSqlQuery query;
    query.prepare("SELECT * FROM users WHERE email = :email AND password = :hashedPassword AND verified = 1");
    query.bindValue(":email", email);
    query.bindValue(":hashedPassword", hashedPassword);

    if (!query.exec() || !query.next()) {
        QMessageBox::warning(this, "Invalid credentials", "Please check your email and password");
        return;
    }

    // Successful login
    QString userType = query.value("user_type").toString();
    int userId = query.value("id").toInt();

    if (userType == "Cargo Owner") {
        CargoOwnerForm *cargoOwnerForm = new CargoOwnerForm(userId);
        cargoOwnerForm->show();
        this->close();
    } else {
        QMessageBox::information(this, "Login successful", "Welcome back, " + query.value("username").toString());
    }

    ui->usernameLineEdit_2->clear();
    ui->emailLineEdit_2->clear();
    ui->passwordLineEdit_2->clear();
}

