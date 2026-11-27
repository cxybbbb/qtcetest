#include "PluginManager.h"

#include "IOperationPlugin.h"
#include "LogManager.h"

#include <QDir>
#include <QFileInfo>
#include <QLibrary>
#include <QPluginLoader>
#include <QSet>

PluginManager::PluginManager(QObject *parent)
    : QObject(parent)
    , m_logManager(nullptr)
{
}

PluginManager::PluginManager(LogManager *logManager, QObject *parent)
    : QObject(parent)
    , m_logManager(logManager)
{
}

bool PluginManager::loadPlugins(const QString &directoryPath)
{
    if (m_logManager)
        m_logManager->info(QStringLiteral("Scanning plugin directory: %1").arg(directoryPath));

    if (!m_loaders.isEmpty()) {
        m_errors << QStringLiteral("Plugins have already been loaded.");
        if (m_logManager)
            m_logManager->warning(m_errors.constLast());
        return false;
    }

    const QDir directory(directoryPath);
    if (!directory.exists()) {
        m_errors << QStringLiteral("Plugin directory does not exist: %1").arg(directoryPath);
        if (m_logManager)
            m_logManager->error(m_errors.constLast());
        return false;
    }

    QSet<QString> pluginIds;
    QSet<QString> operationIds;
    const QFileInfoList files = directory.entryInfoList(QDir::Files, QDir::Name);
    for (const QFileInfo &file : files) {
        if (!QLibrary::isLibrary(file.fileName()))
            continue;

        QPluginLoader *loader = new QPluginLoader(file.absoluteFilePath(), this);
        QObject *instance = loader->instance();
        if (!instance) {
            m_errors << QStringLiteral("Failed to load %1: %2")
                        .arg(file.fileName(), loader->errorString());
            if (m_logManager)
                m_logManager->error(m_errors.constLast());
            delete loader;
            continue;
        }

        IOperationPlugin *plugin = qobject_cast<IOperationPlugin *>(instance);
        if (!plugin) {
            m_errors << QStringLiteral("Unsupported plugin interface: %1").arg(file.fileName());
            if (m_logManager)
                m_logManager->error(m_errors.constLast());
            loader->unload();
            delete loader;
            continue;
        }
        if (plugin->pluginId().isEmpty() || pluginIds.contains(plugin->pluginId())) {
            m_errors << QStringLiteral("Invalid or duplicate plugin id in %1").arg(file.fileName());
            if (m_logManager)
                m_logManager->error(m_errors.constLast());
            loader->unload();
            delete loader;
            continue;
        }

        bool valid = true;
        QSet<QString> pluginOperationIds;
        const QList<OperationDescriptor> descriptors = plugin->operations();
        for (const OperationDescriptor &descriptor : descriptors) {
            if (descriptor.id.isEmpty()
                    || descriptor.operandCount < 0
                    || descriptor.operandCount > 2
                    || operationIds.contains(descriptor.id)
                    || pluginOperationIds.contains(descriptor.id)) {
                valid = false;
                break;
            }
            pluginOperationIds.insert(descriptor.id);
        }
        if (!valid || descriptors.isEmpty()) {
            m_errors << QStringLiteral("Invalid or duplicate operation metadata in %1")
                        .arg(file.fileName());
            if (m_logManager)
                m_logManager->error(m_errors.constLast());
            loader->unload();
            delete loader;
            continue;
        }

        pluginIds.insert(plugin->pluginId());
        for (const OperationDescriptor &descriptor : descriptors)
            operationIds.insert(descriptor.id);
        m_loaders.append(loader);
        m_plugins.append(plugin);
        if (m_logManager) {
            m_logManager->info(QStringLiteral("Loaded plugin %1 from %2")
                               .arg(plugin->pluginId(), file.fileName()));
        }
    }

    if (m_plugins.isEmpty() && m_errors.isEmpty()) {
        m_errors << QStringLiteral("No operation plugins found in: %1").arg(directoryPath);
        if (m_logManager)
            m_logManager->error(m_errors.constLast());
    }
    return !m_plugins.isEmpty();
}

IOperationPlugin *PluginManager::pluginForOperation(const QString &operationId) const
{
    for (IOperationPlugin *plugin : m_plugins) {
        const QList<OperationDescriptor> descriptors = plugin->operations();
        for (const OperationDescriptor &descriptor : descriptors) {
            if (descriptor.id == operationId)
                return plugin;
        }
    }
    return nullptr;
}

QStringList PluginManager::missingOperations(const QStringList &operationIds) const
{
    QStringList missing;
    for (const QString &operationId : operationIds) {
        if (!pluginForOperation(operationId))
            missing.append(operationId);
    }
    return missing;
}

QList<IOperationPlugin *> PluginManager::plugins() const
{
    return m_plugins;
}

QStringList PluginManager::errors() const
{
    return m_errors;
}
