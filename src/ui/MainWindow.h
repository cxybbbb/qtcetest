#ifndef QTCALCULATOR_MAINWINDOW_H
#define QTCALCULATOR_MAINWINDOW_H

#include <QMainWindow>
#include <QList>

#include "ConfigManager.h"

class CalculatorController;
class HistoryWidget;
class IOperationPlugin;
class LogManager;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(IOperationPlugin *operationPlugin, QWidget *parent = nullptr);
    explicit MainWindow(const QList<IOperationPlugin *> &operationPlugins,
                        QWidget *parent = nullptr);
    MainWindow(const QList<IOperationPlugin *> &operationPlugins,
               ConfigManager *configManager,
               LogManager *logManager,
               QWidget *parent = nullptr);

private:
    void openSettings();

    CalculatorController *m_controller;
    HistoryWidget *m_history;
    ConfigManager m_defaultConfigManager;
    ConfigManager *m_configManager;
    LogManager *m_logManager;
    int m_maximumHistoryCount;
};

#endif
