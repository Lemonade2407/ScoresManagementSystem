QT       += core gui
QT       += sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    database.cpp \
    main.cpp \
    log_in.cpp \
    main_page.cpp \
    modify_college_student.cpp \
    modify_middle_student.cpp \
    modify_page.cpp \
    modify_primary_student.cpp

HEADERS += \
    database.h \
    log_in.h \
    main_page.h \
    modify_college_student.h \
    modify_middle_student.h \
    modify_page.h \
    modify_primary_student.h \
    student.h

FORMS += \
    log_in.ui \
    main_page.ui \
    modify_college_student.ui \
    modify_middle_student.ui \
    modify_page.ui \
    modify_primary_student.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    database.sql
