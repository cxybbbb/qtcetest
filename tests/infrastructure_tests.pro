TEMPLATE = app
TARGET = test_infrastructure
CONFIG += testcase console c++11
QT += core testlib
QT -= gui

greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= c++11
    CONFIG += c++17
}

INCLUDEPATH += $$PWD/../src/services
LIBS += -L$$OUT_PWD/../lib -lcalculator_services
SOURCES += $$PWD/test_infrastructure.cpp
HEADERS += $$PWD/../src/services/ConfigManager.h \
           $$PWD/../src/services/LogManager.h
