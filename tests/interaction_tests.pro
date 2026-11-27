TEMPLATE = app
TARGET = test_interaction
CONFIG += testcase console c++11
QT += core widgets testlib

greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= c++11
    CONFIG += c++17
}

INCLUDEPATH += $$PWD/../src/controllers \
               $$PWD/../src/core/calculator \
               $$PWD/../src/interfaces \
               $$PWD/../src/services \
               $$PWD \
               $$PWD/../src/ui
LIBS += -L$$OUT_PWD/../lib -lcalculator_controller -lcalculator_core -lcalculator_services

SOURCES += $$PWD/test_interaction.cpp \
           $$PWD/../src/ui/MainWindow.cpp \
           $$PWD/../src/ui/SettingsDialog.cpp \
           $$PWD/../src/ui/components/DisplayWidget.cpp \
           $$PWD/../src/ui/components/HistoryWidget.cpp \
           $$PWD/../src/ui/components/KeypadWidget.cpp
HEADERS += $$PWD/../src/ui/MainWindow.h \
           $$PWD/../src/ui/SettingsDialog.h \
           $$PWD/../src/ui/components/DisplayWidget.h \
           $$PWD/../src/ui/components/HistoryWidget.h \
           $$PWD/../src/ui/components/KeypadWidget.h \
           $$PWD/../src/services/ConfigManager.h \
           $$PWD/../src/services/LogManager.h \
           $$PWD/../src/interfaces/IOperationPlugin.h \
           $$PWD/TestOperationPlugin.h
