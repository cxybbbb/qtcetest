TEMPLATE = app
TARGET = test_calculator
CONFIG += testcase console c++11
QT += core testlib
QT -= gui

greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= c++11
    CONFIG += c++17
}

INCLUDEPATH += $$PWD/../src/core/calculator \
               $$PWD/../src/interfaces \
               $$PWD
LIBS += -L$$OUT_PWD/../lib -lcalculator_core
SOURCES += $$PWD/test_calculator.cpp
HEADERS += $$PWD/TestOperationPlugin.h \
           $$PWD/../src/interfaces/IOperationPlugin.h
