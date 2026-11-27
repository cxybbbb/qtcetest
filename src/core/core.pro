TEMPLATE = lib
TARGET = calculator_core
CONFIG += staticlib c++11
QT += core
QT -= gui

greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= c++11
    CONFIG += c++17
}

DESTDIR = $$OUT_PWD/../../lib
INCLUDEPATH += $$PWD/calculator \
               $$PWD/../interfaces
SOURCES += $$PWD/calculator/CalculatorEngine.cpp \
           $$PWD/calculator/CalculatorState.cpp
HEADERS += $$PWD/calculator/CalculatorEngine.h \
           $$PWD/calculator/CalculatorState.h \
           $$PWD/../interfaces/IOperationPlugin.h
