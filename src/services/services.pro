TEMPLATE = lib
TARGET = calculator_services
CONFIG += staticlib c++11
QT += core
QT -= gui

greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= c++11
    CONFIG += c++17
}

DESTDIR = $$OUT_PWD/../../lib
INCLUDEPATH += $$PWD \
               $$PWD/../interfaces
SOURCES += $$PWD/ConfigManager.cpp \
           $$PWD/LogManager.cpp \
           $$PWD/PluginManager.cpp
HEADERS += $$PWD/ConfigManager.h \
           $$PWD/LogManager.h \
           $$PWD/PluginManager.h \
           $$PWD/../interfaces/IOperationPlugin.h
