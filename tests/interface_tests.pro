TEMPLATE = app
TARGET = test_operation_interface
CONFIG += testcase console c++11
QT += core testlib
QT -= gui

greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= c++11
    CONFIG += c++17
}

INCLUDEPATH += $$PWD/../src/interfaces
SOURCES += $$PWD/test_operation_interface.cpp
HEADERS += $$PWD/../src/interfaces/IOperationPlugin.h
