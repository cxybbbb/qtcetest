#ifndef QTCALCULATOR_PLUGINMANAGER_H
#define QTCALCULATOR_PLUGINMANAGER_H

#include <QObject>
#include <QList>
#include <QStringList>

class IOperationPlugin;
class LogManager;
class QPluginLoader;

class PluginManager : public QObject
{
public:
    explicit PluginManager(QObject *parent = nullptr);
    explicit PluginManager(LogManager *logManager, QObject *parent = nullptr);

    bool loadPlugins(const QString &directoryPath);
    IOperationPlugin *pluginForOperation(const QString &operationId) const;
    QStringList missingOperations(const QStringList &operationIds) const;
    QList<IOperationPlugin *> plugins() const;
    QStringList errors() const;

private:
    QList<QPluginLoader *> m_loaders;
    QList<IOperationPlugin *> m_plugins;
    QStringList m_errors;
    LogManager *m_logManager;
};

#endif
