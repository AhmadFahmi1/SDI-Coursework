/********************************************************************************
** Form generated from reading UI file 'manageProfile.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MANAGEPROFILE_H
#define UI_MANAGEPROFILE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Dialog
{
public:
    QTextBrowser *newUsername;
    QGroupBox *groupBox;
    QDialogButtonBox *buttonBox;
    QTextBrowser *passwordRetype;
    QTextBrowser *password;
    QTextBrowser *email;
    QTextBrowser *newBusinessaddress;
    QTextBrowser *newHomeAddress;
    QComboBox *userType;
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_7;
    QLabel *label_3;
    QLabel *label_8;

    void setupUi(QDialog *Dialog)
    {
        if (Dialog->objectName().isEmpty())
            Dialog->setObjectName(QString::fromUtf8("Dialog"));
        Dialog->resize(499, 497);
        newUsername = new QTextBrowser(Dialog);
        newUsername->setObjectName(QString::fromUtf8("newUsername"));
        newUsername->setGeometry(QRect(160, 80, 256, 31));
        groupBox = new QGroupBox(Dialog);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(0, 30, 451, 431));
        buttonBox = new QDialogButtonBox(groupBox);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setGeometry(QRect(100, 390, 341, 32));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);
        passwordRetype = new QTextBrowser(Dialog);
        passwordRetype->setObjectName(QString::fromUtf8("passwordRetype"));
        passwordRetype->setGeometry(QRect(160, 330, 256, 31));
        password = new QTextBrowser(Dialog);
        password->setObjectName(QString::fromUtf8("password"));
        password->setGeometry(QRect(160, 290, 256, 31));
        email = new QTextBrowser(Dialog);
        email->setObjectName(QString::fromUtf8("email"));
        email->setGeometry(QRect(160, 250, 256, 31));
        newBusinessaddress = new QTextBrowser(Dialog);
        newBusinessaddress->setObjectName(QString::fromUtf8("newBusinessaddress"));
        newBusinessaddress->setGeometry(QRect(160, 160, 256, 31));
        newHomeAddress = new QTextBrowser(Dialog);
        newHomeAddress->setObjectName(QString::fromUtf8("newHomeAddress"));
        newHomeAddress->setGeometry(QRect(160, 120, 256, 31));
        userType = new QComboBox(Dialog);
        userType->addItem(QString());
        userType->addItem(QString());
        userType->addItem(QString());
        userType->addItem(QString());
        userType->setObjectName(QString::fromUtf8("userType"));
        userType->setGeometry(QRect(160, 200, 251, 41));
        widget = new QWidget(Dialog);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(10, 80, 148, 291));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));

        verticalLayout->addWidget(label);

        label_2 = new QLabel(widget);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        verticalLayout->addWidget(label_2);

        label_4 = new QLabel(widget);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        verticalLayout->addWidget(label_4);

        label_5 = new QLabel(widget);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        verticalLayout->addWidget(label_5);

        label_7 = new QLabel(widget);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        verticalLayout->addWidget(label_7);

        label_3 = new QLabel(widget);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        verticalLayout->addWidget(label_3);

        label_8 = new QLabel(widget);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        verticalLayout->addWidget(label_8);


        retranslateUi(Dialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), Dialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), Dialog, SLOT(reject()));

        QMetaObject::connectSlotsByName(Dialog);
    } // setupUi

    void retranslateUi(QDialog *Dialog)
    {
        Dialog->setWindowTitle(QApplication::translate("Dialog", "Dialog", nullptr));
        groupBox->setTitle(QApplication::translate("Dialog", "Change Details", nullptr));
        userType->setItemText(0, QApplication::translate("Dialog", "Driver", nullptr));
        userType->setItemText(1, QApplication::translate("Dialog", "Cargo Owner", nullptr));
        userType->setItemText(2, QApplication::translate("Dialog", "Transport Company", nullptr));
        userType->setItemText(3, QString());

        label->setText(QApplication::translate("Dialog", "New Username", nullptr));
        label_2->setText(QApplication::translate("Dialog", "New Home Address", nullptr));
        label_4->setText(QApplication::translate("Dialog", "New Business address", nullptr));
        label_5->setText(QApplication::translate("Dialog", "Type of User", nullptr));
        label_7->setText(QApplication::translate("Dialog", "E-mail", nullptr));
        label_3->setText(QApplication::translate("Dialog", "Password", nullptr));
        label_8->setText(QApplication::translate("Dialog", "Re-type Password", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Dialog: public Ui_Dialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MANAGEPROFILE_H
