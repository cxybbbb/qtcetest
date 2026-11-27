TEMPLATE = lib
TARGET = calculator_controller
CONFIG += staticlib c++11
QT += core
QT -= gui

greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= c++11
    CONFIG += c++17
}

DESTDIR = $$OUT_PWD/../../lib
INCLUDEPATH += $$PWD \
               $$PWD/../core/calculator \
               $$PWD/../interfaces
SOURCES += $$PWD/CalculatorController.cpp
HEADERS += $$PWD/CalculatorController.h \
           $$PWD/../interfaces/IOperationPlugin.h
