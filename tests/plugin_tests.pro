TEMPLATE = app
TARGET = test_plugins
CONFIG += testcase console c++11
QT += core testlib
QT -= gui

greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= c++11
    CONFIG += c++17
}

INCLUDEPATH += $$PWD/../src/interfaces \
               $$PWD/../src/services
LIBS += -L$$OUT_PWD/../lib -lcalculator_services
SOURCES += $$PWD/test_plugins.cpp
HEADERS += $$PWD/../src/interfaces/IOperationPlugin.h \
           $$PWD/../src/services/LogManager.h \
           $$PWD/../src/services/PluginManager.h
