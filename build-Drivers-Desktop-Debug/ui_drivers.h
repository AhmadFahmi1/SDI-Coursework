/********************************************************************************
** Form generated from reading UI file 'drivers.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DRIVERS_H
#define UI_DRIVERS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_drivers
{
public:
    QWidget *centralwidget;
    QPushButton *manageProfile;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QListView *notifications;
    QLabel *label;
    QPushButton *orderHistory;
    QPushButton *logOut;
    QWidget *verticalLayoutWidget_2;
    QVBoxLayout *verticalLayout_2;
    QTableView *currentOrders;
    QWidget *verticalLayoutWidget_3;
    QVBoxLayout *verticalLayout_3;
    QListView *messages;
    QLabel *label_2;
    QLabel *label_3;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *drivers)
    {
        if (drivers->objectName().isEmpty())
            drivers->setObjectName(QString::fromUtf8("drivers"));
        drivers->resize(818, 589);
        centralwidget = new QWidget(drivers);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        manageProfile = new QPushButton(centralwidget);
        manageProfile->setObjectName(QString::fromUtf8("manageProfile"));
        manageProfile->setGeometry(QRect(20, 10, 131, 25));
        verticalLayoutWidget = new QWidget(centralwidget);
        verticalLayoutWidget->setObjectName(QString::fromUtf8("verticalLayoutWidget"));
        verticalLayoutWidget->setGeometry(QRect(630, 50, 160, 421));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        notifications = new QListView(verticalLayoutWidget);
        notifications->setObjectName(QString::fromUtf8("notifications"));

        verticalLayout->addWidget(notifications);

        label = new QLabel(centralwidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(630, 30, 158, 17));
        orderHistory = new QPushButton(centralwidget);
        orderHistory->setObjectName(QString::fromUtf8("orderHistory"));
        orderHistory->setGeometry(QRect(210, 10, 111, 25));
        logOut = new QPushButton(centralwidget);
        logOut->setObjectName(QString::fromUtf8("logOut"));
        logOut->setGeometry(QRect(60, 500, 83, 25));
        verticalLayoutWidget_2 = new QWidget(centralwidget);
        verticalLayoutWidget_2->setObjectName(QString::fromUtf8("verticalLayoutWidget_2"));
        verticalLayoutWidget_2->setGeometry(QRect(40, 90, 281, 381));
        verticalLayout_2 = new QVBoxLayout(verticalLayoutWidget_2);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        currentOrders = new QTableView(verticalLayoutWidget_2);
        currentOrders->setObjectName(QString::fromUtf8("currentOrders"));

        verticalLayout_2->addWidget(currentOrders);

        verticalLayoutWidget_3 = new QWidget(centralwidget);
        verticalLayoutWidget_3->setObjectName(QString::fromUtf8("verticalLayoutWidget_3"));
        verticalLayoutWidget_3->setGeometry(QRect(330, 90, 271, 381));
        verticalLayout_3 = new QVBoxLayout(verticalLayoutWidget_3);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        messages = new QListView(verticalLayoutWidget_3);
        messages->setObjectName(QString::fromUtf8("messages"));

        verticalLayout_3->addWidget(messages);

        label_2 = new QLabel(centralwidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(130, 70, 111, 17));
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(420, 70, 141, 17));
        drivers->setCentralWidget(centralwidget);
        menubar = new QMenuBar(drivers);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 818, 22));
        drivers->setMenuBar(menubar);
        statusbar = new QStatusBar(drivers);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        drivers->setStatusBar(statusbar);

        retranslateUi(drivers);

        QMetaObject::connectSlotsByName(drivers);
    } // setupUi

    void retranslateUi(QMainWindow *drivers)
    {
        drivers->setWindowTitle(QApplication::translate("drivers", "drivers", nullptr));
        manageProfile->setText(QApplication::translate("drivers", "Manage Profile", nullptr));
        label->setText(QApplication::translate("drivers", "Notifications", nullptr));
        orderHistory->setText(QApplication::translate("drivers", "Order History", nullptr));
        logOut->setText(QApplication::translate("drivers", "LOG OUT", nullptr));
        label_2->setText(QApplication::translate("drivers", "Current Orders", nullptr));
        label_3->setText(QApplication::translate("drivers", "Messages", nullptr));
    } // retranslateUi

};

namespace Ui {
    class drivers: public Ui_drivers {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DRIVERS_H
