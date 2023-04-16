QT       += core gui sql network widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
LIBS += -lcrypto++
INCLUDEPATH += /path/to/crypto++

#RESOURCES += resources.qrc

SOURCES += \
    AddCargoDialog.cpp \
    CargoOwnerForm.cpp \
    CommentDialog.cpp \
    CreateOrderDialog.cpp \
    DriverDetailsDialog.cpp \
    EditProfileDialog.cpp \
    driver.cpp \
    editdriversprofiledialog.cpp \
    invoice.cpp \
    main.cpp \
    indexmenu.cpp \
    transportationcompany.cpp

HEADERS += \
    AddCargoDialog.h \
    CargoOwnerForm.h \
    CommentDialog.h \
    CreateOrderDialog.h \
    DriverDetailsDialog.h \
    EditProfileDialog.h \
    driver.h \
    editdriversprofiledialog.h \
    indexmenu.h \
    invoice.h \
    orderhistory.h \
    transportationcompany.h

FORMS += \
    AddCargoDialog.ui \
    CargoOwnerForm.ui \
    CommentDialog.ui \
    CreateOrderDialog.ui \
    DriverDetailsDialog.ui \
    EditProfileDialog.ui \
    driver.ui \
    editdriversprofiledialog.ui \
    indexmenu.ui \
    invoice.ui \
    orderhistory.ui \
    transportationcompany.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
