TEMPLATE = lib
TARGET = scientific_operations
CONFIG += plugin c++11
QT += core
QT -= gui

greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= c++11
    CONFIG += c++17
}

win32 {
    CONFIG(debug, debug|release) {
        DESTDIR = $$OUT_PWD/../../app/debug/plugins
    } else {
        DESTDIR = $$OUT_PWD/../../app/release/plugins
    }
} else {
    DESTDIR = $$OUT_PWD/../../app/plugins
}

INCLUDEPATH += $$PWD/../../interfaces
SOURCES += $$PWD/ScientificOperationPlugin.cpp
HEADERS += $$PWD/ScientificOperationPlugin.h \
           $$PWD/../../interfaces/IOperationPlugin.h
