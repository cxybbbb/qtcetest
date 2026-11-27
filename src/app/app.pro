TEMPLATE = app
TARGET = QtCalculator
QT += widgets
CONFIG += c++11

# Qt 6 requires C++17; application sources remain compatible with C++11.
greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= c++11
    CONFIG += c++17
}

INCLUDEPATH += $$PWD/../ui \
               $$PWD/../controllers \
               $$PWD/../core/calculator \
               $$PWD/../interfaces \
               $$PWD/../services
LIBS += -L$$OUT_PWD/../../lib -lcalculator_controller -lcalculator_core -lcalculator_services
SOURCES += $$PWD/main.cpp \
           $$PWD/../ui/MainWindow.cpp \
           $$PWD/../ui/SettingsDialog.cpp \
           $$PWD/../ui/components/DisplayWidget.cpp \
           $$PWD/../ui/components/HistoryWidget.cpp \
           $$PWD/../ui/components/KeypadWidget.cpp
HEADERS += $$PWD/../ui/MainWindow.h \
           $$PWD/../ui/SettingsDialog.h \
           $$PWD/../ui/components/DisplayWidget.h \
           $$PWD/../ui/components/HistoryWidget.h \
           $$PWD/../ui/components/KeypadWidget.h

RESOURCES += $$PWD/../../static/resources.qrc
win32:RC_ICONS = $$PWD/../../static/Icon.ico
